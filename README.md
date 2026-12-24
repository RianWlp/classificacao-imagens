sudo apt-get update

sudo apt-get install -y pkg-config libtesseract-dev libleptonica-dev
pkg-config --version

sudo apt-get install cmake

sudo apt install -y build-essential
g++ --version

sudo apt install -y qt6-base-dev
qmake6 --version

rm -rf build

<!-- Configurar o CMake -->
cmake -B build -DCMAKE_PREFIX_PATH=~/Qt/6.x/gcc_64


cmake --build build -j


<!-- Executar -->
cmake -B build -DCMAKE_PREFIX_PATH=~/Qt/6.x/gcc_64
cmake --build build -j
./build/OCRDemo ~/Pictures/Screenshots/teste-testo.png