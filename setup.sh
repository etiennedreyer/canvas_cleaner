setupATLAS
#lsetup "root 6.14.04-x86_64-slc6-gcc62-opt"
asetup AnalysisBase,21.2.27,here
#lsetup cmake

#Build the project
mkdir -p build
cd build
rm CMakeCache.txt
#If using local install, use the following line instead:
#cmake ../source/canvascleaner
cmake ../source
make

#Ready to run
cd ..
echo
echo 'canvascleaner ready to run using ./build/x86_64-centos7-gcc62-opt/bin/canvascleaner (or ./build/canvascleaner if local)'
