# Arrow_Recognition
Simple software to recognize arrow directions on 8x8 matrix.

### Shape and Direction Analyzer in an 8x8 Matrix
This project is a C program designed to analyze simple, binary "images" (8x8 pixel frames). The main task is to read a binary representation of a frame from a file, clean it of noise, patch potential holes, and then detect the largest "island" (connected ones) to determine its direction (orientation) using center of gravity analysis.

Loading frames from a file: The program reads test data from test_1.txt, recognizing an 8x8 matrix in binary format.

### 🛠️ Compilation and Execution
In main directory wirte following:
```
make && ./arrow_recog
```
This will compile and run the program.
