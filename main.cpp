
#include <iostream>
#include <cmath>
#include <ctime>
#include <cstdlib>

using namespace std;

enum enQuestionsLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };

enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };

struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionsLevel QuestionLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct stQuizz
{
    stQuestion QuestionList[100];
    short NumberOfQuestions;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;
    short NumberOfWrongAnswers = 0;
    short NumberOfRightAnswers = 0;
    bool isPass = false;
};



int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

short ReadHowManyQuestionsFrom1to10()
{
    short numberofquestion = 1;
    do
    {
        cout << " How Many Question Do You Want To Answer from 1 To 10  ?";
        cin >> numberofquestion;
    } while (numberofquestion < 1 || numberofquestion > 10);
    return numberofquestion;
}

enQuestionsLevel ReadQuestionLevel()
{
    short Gamelevel = 0;
    do
    {
        cout << " Enter Question Level [1] Easy , [2] Med , [3] Hard , [4] Mix ? ";
        cin >> Gamelevel;
    } while (Gamelevel < 1 || Gamelevel > 4);
    return (enQuestionsLevel)Gamelevel;
}

enOperationType ReadOperationtype()
{
    short Operationtype = 0;
    do
    {
        cout << " Enter Operation Type  [1] Add , [2] Sub , [3] Mul , [4] Div , [5] Mix ? ";
        cin >> Operationtype;
    } while (Operationtype < 1 || Operationtype > 5);
    return (enOperationType)Operationtype;
}

int SimpleCalculator(int Number1, int Number2, enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return Number1 + Number2;
    case enOperationType::Sub:
        return Number1 - Number2;
    case enOperationType::Mult:
        return Number1 * Number2;
    case enOperationType::Div:
        return (Number2 != 0) ? (Number1 / Number2) : 0;  // Avoid division by zero.
    default:
        return Number1 + Number2;
    }
}

enOperationType GetRandomOpType()
{
    int op = RandomNumber(1, 4);
    return (enOperationType)op;
}

stQuestion GenerateQuestion(enQuestionsLevel QuestionsLevel, enOperationType OpType)
{ 
    stQuestion Question;

    if (QuestionsLevel == enQuestionsLevel::Mix)
    {
        QuestionsLevel = (enQuestionsLevel)RandomNumber(1, 3);
    }

    if (OpType == enOperationType::MixOp)
    {
        OpType = GetRandomOpType();
    }

    Question.OperationType = OpType;

    switch (QuestionsLevel)
    {
     case enQuestionsLevel::EasyLevel:
         Question.Number1 = RandomNumber(1, 10);
         Question.Number2 = RandomNumber(1, 10);

         Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
         Question.QuestionLevel = QuestionsLevel;

         return Question;

     case enQuestionsLevel::MedLevel:
         Question.Number1 = RandomNumber(10, 100);
         Question.Number2 = RandomNumber(10, 100);

         Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
         Question.QuestionLevel = QuestionsLevel;

         return Question;

     case enQuestionsLevel::HardLevel:
         Question.Number1 = RandomNumber(100, 1000);
         Question.Number2 = RandomNumber(100, 1000);

         Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
         Question.QuestionLevel = QuestionsLevel;

         return Question;
    }

}

string GetOpTypeSymbol(enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return "+";
    case enOperationType::Sub:
        return "-";
    case enOperationType::Mult:
        return "x";
    case enOperationType::Div:
        return "/";
    default:
        return "Mix";
    }
}

void GenerateQUIZZQustion(stQuizz &QUIZZ)
{

    for (int Qustion = 0; Qustion <= QUIZZ.NumberOfQuestions; Qustion++)
    {
        QUIZZ.QuestionList[Qustion] = GenerateQuestion(QUIZZ.QuestionsLevel, QUIZZ.OpType);
    }
}

void PrintTheQuestion(stQuizz& QUIZZ, short QuestionNumber)
{
    cout << "\nQuestion [" << QuestionNumber + 1 << "/" << QUIZZ.NumberOfQuestions << "]\n";
    cout << QUIZZ.QuestionList[QuestionNumber].Number1 << endl;
    cout << QUIZZ.QuestionList[QuestionNumber].Number2 <<" " ;
    cout << GetOpTypeSymbol(QUIZZ.QuestionList[QuestionNumber].OperationType) << endl;
    cout << "_____________" << endl;
        
}

int ReadPlayerAnswer()
{
    int answer = 0;
    cin >> answer;
    return answer;

}

void SetScreenColor(bool Right)
{
    if (Right)
        system("color 2F"); // Green for correct answers.
    else
    {
        system("color 4F"); // Red for incorrect answers.
        cout << "\a"; // Plays an alert sound.
    }
}

void CorrectTheQuestionAnswers (stQuizz& QUIZZ, short QuestionNumber)
{
    if (QUIZZ.QuestionList[QuestionNumber].PlayerAnswer!= QUIZZ.QuestionList[QuestionNumber].CorrectAnswer)
    {
        QUIZZ.QuestionList[QuestionNumber].AnswerResult = false;
        QUIZZ.NumberOfWrongAnswers++;

        cout << "Wrong Answers :-( \n ";
        cout << " The Right Answers Is : ";
        cout << QUIZZ.QuestionList[QuestionNumber].CorrectAnswer << endl;
    }
    else
    {
        QUIZZ.QuestionList[QuestionNumber].AnswerResult = true;
        QUIZZ.NumberOfRightAnswers++;
        cout << "  Right Answers :-) \n";
    }
    cout << endl;
    SetScreenColor(QUIZZ.QuestionList[QuestionNumber].AnswerResult);
}

void AskAndCorrectQuestionListAnswers(stQuizz& Quizz)
{
    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
    {
        PrintTheQuestion(Quizz, QuestionNumber);
        Quizz.QuestionList[QuestionNumber].PlayerAnswer = ReadPlayerAnswer();
        CorrectTheQuestionAnswers(Quizz, QuestionNumber);
    }
    Quizz.isPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);
}


string GetfinalResulutText(bool isPass)
{
    if (isPass == true)
        return "Is Pass  :-) ";
    else
        return "Is Fail  :-( ";
}

string generalOperationName(enOperationType OperationType)
{
    string Operation[5] = { "+" , "-" , "*" , "/" , "Mix" };
    return Operation[OperationType - 1];
}

string LevelName(enQuestionsLevel Levelname)
{
    string nameoflevel[4] = { "Easy" , "Med" , "Hard" , "Mix" };
    return nameoflevel[Levelname - 1];
}

void PrietQuizResulut(stQuizz& Quizz)
{
    cout << "\n";
    cout << "__________________________________________________________________" << endl;
    cout << "                  The Final Result " << GetfinalResulutText(Quizz.isPass) <<  endl;
    cout << "__________________________________________________________________" << endl;
    cout << "____________________________________________________________" << endl;
    cout << " Number of Question : " << Quizz.NumberOfQuestions << endl;
    cout << " Question Level     : " << LevelName(Quizz.QuestionsLevel) << endl;
    cout << " Operation Type     : " << generalOperationName(Quizz.OpType) << endl;
    cout << " Right Answers      : " << Quizz.NumberOfRightAnswers << endl;
    cout << " Wrong Answers      : " << Quizz.NumberOfWrongAnswers << endl;
    cout << "____________________________________________________________" << endl;

}

void ResetScreen()
{
    system("cls");
    system("color 0F");

}

void PlayGame()
{
    stQuizz QUIZZ;
    QUIZZ.NumberOfQuestions = ReadHowManyQuestionsFrom1to10();
    QUIZZ.QuestionsLevel = ReadQuestionLevel();
    QUIZZ.OpType = ReadOperationtype();

    GenerateQUIZZQustion(QUIZZ);
    AskAndCorrectQuestionListAnswers(QUIZZ);
    PrietQuizResulut(QUIZZ);
}

void StartGame()
{
    char PlayAgain = 'y';
    do
    {
       ResetScreen();
        PlayGame();

        cout << endl << " DO YOU LIKE TO PLAY AGEIN ? IF YES INTER 'Y' IF NO INTER 'N'";
        cin >> PlayAgain;

    } while (PlayAgain == 'y' || PlayAgain == 'Y');

}


int main()
{
    srand((unsigned)time(NULL));
   
    StartGame();


    return 0;
}

