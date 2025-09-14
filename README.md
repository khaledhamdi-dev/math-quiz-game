# Math Quiz Game (C++)

> This project was created as part of my learning journey in C++ programming.  
> It is a simple, educational project and not intended for professional use.

A console-based **Math Quiz Game** written in C++.  
The player chooses how many questions to answer, the difficulty level, and the type of math operation.  
The program generates random math questions and gives instant feedback after each answer, plus a final result summary.

## Features
- Select number of questions (1–10).
- Choose difficulty: Easy, Medium, Hard, or Mixed.
- Choose operation type: Addition, Subtraction, Multiplication, Division, or Mixed.
- Immediate feedback after each answer (correct or wrong, with the right solution).
- Final summary: number of correct answers, wrong answers, and pass/fail result.

## Technologies Used
- **C++** (iostream, cmath, ctime, cstdlib).

## How to Run
1. Clone the repository:
   ```bash
   git clone https://github.com/khaledhamdi-dev/math-quiz-game.git
   ```
2. Open the project in your C++ IDE or terminal.
3. Compile and run:
   ```bash
   g++ main.cpp -o quiz
   ./quiz
   ```

## Future Improvements
- Add a timer for each question.
- Store results in a file.
- More advanced operations (modulus, powers).
