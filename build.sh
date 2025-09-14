g++ src/*.cpp -o main -lvulkan -lglfw
mkdir -p build
mv main build --force
./build/main