{ pkgs ? import <nixpkgs> {} }:

let
  pico-sdk = pkgs.fetchFromGitHub {
    owner = "raspberrypi";
    repo = "pico-sdk";
    rev = "2.1.0";
    fetchSubmodules = true;
    hash = "sha256-nLn6H/P79Jbk3/TIowH2WqmHFCXKEy7lgs7ZqhqJwDM=";
  };
in
pkgs.mkShell {
  nativeBuildInputs = with pkgs; [
    bear
    cmake
    ninja
    python3	# my soul hurts looking at this
    gcc-arm-embedded
    picotool
  ];

  PICO_SDK_PATH = "${pico-sdk}";
  PICO_BOARD = "pico2";
  PICO_SDK_FETCH_FROM_GIT = "OFF";
  PICO_COMPILER = "pico_arm_cortex_m33_gcc";

	shellHook = ''
    GCC_BASE="${pkgs.gcc-arm-embedded}"
    GCC_VER="$(${pkgs.gcc-arm-embedded}/bin/arm-none-eabi-gcc -dumpversion)"

cat << EOF > .clangd
CompileFlags:
  Add:
    - --target=arm-none-eabi
    - -mcpu=cortex-m33
    - -nostdinc
    - -nostdinc++
    - -isystem''${GCC_BASE}/arm-none-eabi/include/c++/''${GCC_VER}
    - -isystem''${GCC_BASE}/arm-none-eabi/include/c++/''${GCC_VER}/arm-none-eabi
    - -isystem''${GCC_BASE}/arm-none-eabi/include/c++/''${GCC_VER}/backward
    - -isystem''${GCC_BASE}/lib/gcc/arm-none-eabi/''${GCC_VER}/include
    - -isystem''${GCC_BASE}/lib/gcc/arm-none-eabi/''${GCC_VER}/include-fixed
    - -isystem''${GCC_BASE}/arm-none-eabi/include
  Remove:
    - -mthumb
    - -f*
EOF

		build() {
			(cd build && make -j''$(nproc))
		}
		flash() {
			sudo ''$(which picotool) load -f -x "''${1:-build/hello_world.elf}"
		}
	'';
}

