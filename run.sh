
ARGS=("$@")

mkdir build
cd build

cmake ../ 

make

if [ $? -ne 0 ]; then
    echo "Building the executable failed!"
    exit 1
fi

if [ -f "./imgproc" ]; then
clear
./imgproc "${ARGS[@]}"
else
echo "Executable was not found"
fi

echo " " 