{
  description = "Almanac: Mail, Calendar and Contacts (Rust + Qt Quick)";

  # nixos-26.05, pinned in flake.lock to the same revision as the system's
  # own nixpkgs (/etc/nixos). Keep the two together: Almanac then uses the very
  # Qt build the desktop's plugins (Breeze style, Plasma theme) were made for.
  # On a newer Qt they can't load and menus and dialogs lose the desktop look.
  # It still starts when the two drift apart: the desktop's plugins from
  # another Qt release are kept out at start (include/craft_plugins.h).
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAll = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});

      # The Qt modules Almanac uses, merged into one tree with qmake (what
      # cxx-qt's build reads to find Qt).
      qtFor = pkgs: with pkgs.qt6; [ qtbase qtdeclarative qtsvg qtwebengine qtwebchannel qtpositioning qtwayland ];
      qtEnvFor = pkgs: pkgs.qt6.env "qt-almanac-${pkgs.qt6.qtbase.version}" ((builtins.tail (qtFor pkgs)) ++ [ pkgs.libGL ]);

      # The sources without build output, pictures or the local Qt link.
      srcFor = pkgs: pkgs.lib.cleanSourceWith {
        src = ./.;
        filter = path: type:
          let name = baseNameOf path; in
          !(builtins.elem name [ "target" "shots" ".qt-env" "result" ]);
      };
    in
    {
      packages = forAll (pkgs:
        let
          qtEnv = qtEnvFor pkgs;
          cargoDeps = pkgs.rustPlatform.importCargoLock { lockFile = ./Cargo.lock; };
          # Build in a persistent target directory (/var/tmp/cargo-nix, exposed
          # to the sandbox by the system flake) so rebuilds only recompile what
          # changed. Falls back to a throwaway directory when it isn't there.
          # kache stays out of these builds: CARGO_HOME is the build's own.
          persistentCargo = name: cargoArgs: ''
            runHook preBuild
            workDir=$TMPDIR/cargo-nix
            if [ -w /var/tmp/cargo-nix ]; then
              workDir=/var/tmp/cargo-nix/${name}
            fi
            # The store vendor copy only changes with Cargo.lock; the per-build
            # copy gets new mtimes, which would rebuild every dependency.
            # A fixed path for the vendored crates (a symlink, set under the lock
            # below): cargo fingerprints each dependency by its path, so a new
            # vendor folder in the store (any Cargo.lock change) rebuilt them all.
            sed -i "s|^directory = .*|directory = \"$workDir/vendor\"|" "$NIX_BUILD_TOP/.cargo/config.toml"
            (
              # Writable by everyone: each build may run as a different nixbld
              # user. Kept to this subshell so the outputs get normal modes.
              umask 000
              mkdir -p "$workDir/src" "$workDir/target"
              touch "$workDir"
              # One build at a time in this directory: devloop's builds of the
              # working tree (home-services devloop/nix-dev-build) run these
              # same steps, and two syncs into src/ would mix their files.
              exec {lock}>>"$workDir/.lock"
              flock "$lock"
              ln -sfn ${cargoDeps} "$workDir/vendor.new" && mv -fT "$workDir/vendor.new" "$workDir/vendor"
              # Nix seeds GCC with the output's hash (-frandom-seed), which
              # differs per commit and in devloop's builds; bindgen reruns on
              # any change to its clang flags, and everything above it with
              # it. A fixed seed keeps builds deterministic and reusable.
              for v in $(env | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\)=.*-frandom-seed=.*/\1/p'); do
                case ''${!v} in *-frandom-seed=*)
                  export "$v=$(sed 's/-frandom-seed=[^ ]*/-frandom-seed=${name}/g' <<<"''${!v}")" ;;
                esac
              done
              # Only rewrite files whose content changed (cargo checks mtimes).
              rsync -rc --no-times --no-perms --chmod=a+rwX --delete ./ "$workDir/src/"
              # mold links several times faster than the default linker.
              export RUSTFLAGS="''${RUSTFLAGS:-} -C link-arg=-fuse-ld=mold"
              # The linker wrapper rejects output paths outside the build dir.
              export NIX_ENFORCE_PURITY=0
              cd "$workDir/src"
              # cxx-qt copies its QML exports with fs::copy, which also
              # chmods the destination: that fails on a file left by another
              # nixbld user. The exports are regenerated every build anyway.
              rm -rf "$workDir/target/cxxqt"
              # Build scripts that copy files out of the read-only store
              # (fs::copy keeps the mode): libsqlite3-sys its bindings,
              # libssh2-sys and lzfse-sys their headers. A copy left by
              # another nixbld user is read-only to this one and the script
              # panics (lzfse.h, 2026-11-25). Any build-script run whose out/
              # holds a file this user can't write goes, fingerprint
              # included: with only out/ removed cargo still thinks the
              # script ran and the crate then fails to find its outputs.
              for d in "$workDir"/target/*/build/*; do
                [ -d "$d/out" ] || continue
                if [ -n "$(find "$d/out" -type f ! -writable -print -quit 2>/dev/null)" ]; then
                  rm -rf "$d" "$(dirname "$(dirname "$d")")/.fingerprint/$(basename "$d")"
                  continue
                fi
              done
              # fs::copy also chmods its destination, which only the owner
              # may: a writable file another nixbld user left in a build
              # script's out/ still fails (tree-sitter's stdlib-symbols.txt,
              # 2026-11-30). Copy such files over themselves (mode and times
              # kept) so this user owns them; cheaper than rerunning scripts.
              find "$workDir"/target -path '*/build/*/out/*' -type f ! -user "$(id -u)" -print0 2>/dev/null |
                while IFS= read -r -d "" f; do
                  cp -p "$f" "$f.own" 2>/dev/null && mv -f "$f.own" "$f" || rm -f "$f.own"
                done
              # A build script that copies a read-only file out of the store
              # (libsqlite3-sys's bindgen.rs) leaves a read-only copy, and its next
              # run can't copy over it: make such files writable first.
              find "$workDir"/target -path '*/build/*/out/*' -type f -user "$(id -u)" ! -perm -u+w \
                -exec chmod a+rwX {} + 2>/dev/null || true
              # The dev profile for incremental builds, but optimized as for
              # everyday use (it's the installed app): -O3, no debug info, no
              # debug assertions or overflow checks, whatever Cargo.toml's
              # dev profile says (it's for quick test builds).
              CARGO_PROFILE_DEV_OPT_LEVEL=3 CARGO_PROFILE_DEV_DEBUG=false \
              CARGO_PROFILE_DEV_DEBUG_ASSERTIONS=false CARGO_PROFILE_DEV_OVERFLOW_CHECKS=false \
              CARGO_HOME="$NIX_BUILD_TOP/.cargo" CARGO_TARGET_DIR="$workDir/target" \
                cargo build ${cargoArgs} --offline --locked -j "$NIX_BUILD_CORES"
              find "$workDir/target" -mindepth 1 -user "$(id -u)" ! -perm -o+w -exec chmod a+rwX {} + 2>/dev/null || true
            )
            ln -sfn "$workDir/target" target
            runHook postBuild
          '';
          almanac = pkgs.rustPlatform.buildRustPackage {
            pname = "almanac";
            version = "0.1.0";
            src = srcFor pkgs;
            inherit cargoDeps;
            nativeBuildInputs = [ pkgs.pkg-config pkgs.qt6.wrapQtAppsHook qtEnv pkgs.rsync pkgs.mold pkgs.flock ];
            # NixOS 26.11's cargo hook sets RUSTONIG_SYSTEM_LIBONIG=1: provide oniguruma.
            buildInputs = (qtFor pkgs) ++ [ pkgs.libGL pkgs.dbus pkgs.oniguruma pkgs.openssl ];
            # Qt's build hooks point QMAKE at qtbase alone; the build needs the
            # merged tree (it finds each module's files through it).
            preBuild = ''
              export QMAKE=${qtEnv}/bin/qmake
            '';
            # The dev profile (optimized, incremental). devloop runs these
            # same steps on the working tree at every save, in the same
            # directory, so the system's build of a commit compiles nothing.
            buildPhase = persistentCargo "almanac" "--profile dev --bin almanac";
            installPhase = ''
              runHook preInstall
              install -Dm755 target/debug/almanac $out/bin/almanac
              runHook postInstall
            '';
            # Tests that need a desktop session (D-Bus, KWin) don't run in the build sandbox.
            doCheck = false;
            postInstall = ''
              install -Dm644 icons/almanac.svg $out/share/icons/hicolor/scalable/apps/almanac.svg
              install -Dm644 /dev/stdin $out/share/applications/almanac.desktop <<EOF
              [Desktop Entry]
              Type=Application
              Name=Almanac
              GenericName=Mail, Calendar and Contacts
              Comment=Mail, calendars and contacts in one app
              Exec=almanac %u
              MimeType=x-scheme-handler/mailto;
              Icon=almanac
              Categories=Office;Network;Email;Calendar;ContactManagement;
              StartupWMClass=almanac
              Terminal=false
              EOF
            '';
            meta = {
              description = "Mail, Calendar and Contacts in one desktop app";
              mainProgram = "almanac";
              platforms = systems;
            };
          };
        in
        { default = almanac; inherit almanac; });

      apps = forAll (pkgs: {
        default = { type = "app"; program = "${self.packages.${pkgs.stdenv.hostPlatform.system}.default}/bin/almanac"; };
      });

      # `nix develop`: Rust and the same Qt, with qmake where the build looks.
      devShells = forAll (pkgs:
        let qtEnv = qtEnvFor pkgs; in
        {
          default = pkgs.mkShell {
            packages = [ pkgs.cargo pkgs.rustc pkgs.clippy pkgs.rustfmt pkgs.pkg-config qtEnv pkgs.libGL pkgs.dbus pkgs.openssl pkgs.watchexec ];
            QMAKE = "${qtEnv}/bin/qmake";
            # Link with this shell's compiler, whatever ~/.cargo/config.toml
            # names: a system clang links against the system's (older) glibc,
            # and the binary then can't load this nixpkgs' Qt.
            "CARGO_TARGET_${pkgs.stdenv.hostPlatform.rust.cargoEnvVarTarget}_LINKER" = "cc";
            shellHook = ''
              # The build also finds Qt through this link when QMAKE isn't set.
              ln -sfn ${qtEnv} .qt-env
              # mkShell adds "-rpath $out/lib" (under this folder) to the link
              # flags; a space in the folder path splits it and breaks linking.
              # Nothing is installed to $out in a dev shell, so drop it.
              export NIX_LDFLAGS="''${NIX_LDFLAGS//"-rpath $out/lib"/}"
            '';
          };
        });
    };
}
