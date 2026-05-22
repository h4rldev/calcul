{
  description = "The flake for calcul";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
    htils.url = "github:h4rldev/htils";
  };

  outputs = {
    self,
    nixpkgs,
    flake-utils,
    htils,
  }:
    flake-utils.lib.eachDefaultSystem (system: let
      pkgs = import nixpkgs {inherit system;};
      htils_pkg = htils.packages.${system}.default;
      htils_doc = htils.packages.${system}.default.doc;
    in {
      devShells.default = pkgs.mkShell {
        name = "calcul";

        buildInputs = with pkgs; [
          mold
          glibc
          glibc.static
          htils_pkg
          htils_doc

          sdl3
          sdl3-ttf
          sdl3-image
        ];

        packages = with pkgs; [
          bear
          just
          doxygen
          h2o

          nixd
          prettierd
          doctoc
          clang-tools
        ];

        shellHook = ''
          mkdir -p .shell-docs
          ln -sf ${htils_doc}/share/doc/htils .shell-docs/htils
          echo "Docs available at .shell-docs/htils/index.html"
        '';
      };
    });
}
