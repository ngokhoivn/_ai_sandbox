find citta/ kaya/ -type f \( -name "*.hpp" -o -name "*.cpp" -o -name "*.c" -o -name "*.h" \) -exec sed -i 's/zen::config::indriya::/zen::matrix::domain::/g' {} +
find citta/ kaya/ -type f \( -name "*.hpp" -o -name "*.cpp" -o -name "*.c" -o -name "*.h" \) -exec sed -i 's/zen::config::opcode::/zen::matrix::opcode::/g' {} +
find citta/ kaya/ -type f \( -name "*.hpp" -o -name "*.cpp" -o -name "*.c" -o -name "*.h" \) -exec sed -i 's/zen::config::math::/zen::matrix::physiology::/g' {} +
find citta/ kaya/ -type f \( -name "*.hpp" -o -name "*.cpp" -o -name "*.c" -o -name "*.h" \) -exec sed -i 's/zen::config::/zen::matrix::topology::/g' {} +
