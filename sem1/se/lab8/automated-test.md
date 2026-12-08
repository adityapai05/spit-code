Install Google Test
```
sudo apt update
sudo apt install libgtest-dev
```

Compile test
```
g++ -std=c++17 -D_GLIBCXX_ASSERTIONS test_matrix.cpp -o matrix_tests -lgtest -lgtest_main -pthread
```

Run test
```
./matrix_tests --gtest_color=yes
```

Run Individual Tests
```
./matrix_tests --gtest_filter="UnitTesting.*"
```

Run test and save result in text file
```
./matrix_tests --gtest_color=no | tee test_results.txt
```