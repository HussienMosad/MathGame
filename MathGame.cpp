#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enOprationType { Add = 1, Sub = 2, Mul = 3, Div = 4, Mix = 5 };
enum enQuestionLevel { Easy = 1, Mid = 2, Hard = 3 };

struct StQuestion {
    int Number1 = 0;
    int Number2 = 0;
    enQuestionLevel QuestionLevel;
    enOprationType OpType;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

int RandomNumber(int From, int To) {
    return rand() % (To - From + 1) + From;
}

string GetOpTypeSymbol(enOprationType OpType) {
    switch (OpType) {
        case enOprationType::Add: return "+";
        case enOprationType::Sub: return "-";
        case enOprationType::Mul: return "*";
        case enOprationType::Div: return "/";
        default: return "?";
    }
}

int SimpleCalc(int Number1, int Number2, enOprationType OpType) {
    switch (OpType) {
        case enOprationType::Add: return Number1 + Number2;
        case enOprationType::Sub: return Number1 - Number2;
        case enOprationType::Mul: return Number1 * Number2;
        case enOprationType::Div:
            return (Number2 == 0 ? 0 : Number1 / Number2);
        default: return 0;
    }
}

enOprationType GetRandomOperationType() {
    return (enOprationType)RandomNumber(1, 4);
}

StQuestion GenerateQuestion(enQuestionLevel QuestionLevel, enOprationType OpType) {
    StQuestion Question;


    if (OpType == enOprationType::Mix) {
        Question.OpType = GetRandomOperationType();
    } else {
        Question.OpType = OpType;
    }

    switch (QuestionLevel) {
        case enQuestionLevel::Easy:
            Question.Number1 = RandomNumber(1, 10);
            Question.Number2 = RandomNumber(1, 10);
            break;
        case enQuestionLevel::Mid:
            Question.Number1 = RandomNumber(10, 50);
            Question.Number2 = RandomNumber(10, 50);
            break;
        case enQuestionLevel::Hard:
            Question.Number1 = RandomNumber(50, 100);
            Question.Number2 = RandomNumber(50, 100);
            break;
    }

    Question.CorrectAnswer = SimpleCalc(Question.Number1, Question.Number2, Question.OpType);
    Question.QuestionLevel = QuestionLevel;
    return Question;
}

enQuestionLevel GetQuestionLevel() {
    int QLevel;
    cout << "\nEnter Question Level [1]:Easy [2]:Med [3]:Hard ? ";
    cin >> QLevel;
    return (enQuestionLevel)QLevel;
}

enOprationType GetOpType() {
    int OpType;
    cout << "Enter Operation Type [1]:Add [2]:Sub [3]:Mul [4]:Div [5]:Mix ? ";
    cin >> OpType;
    return (enOprationType)OpType;
}

int HowManyQuestion() {
    int NumberOfQuestion;
    cout << "How Many Questions Do You Want To Answer? ";
    cin >> NumberOfQuestion;
    return NumberOfQuestion;
}

void ResetColor() {
    system("color 07");
}

void StartGame() {
    int NumberOfQuestions = HowManyQuestion();
    enQuestionLevel QuestionLevel = GetQuestionLevel();
    enOprationType OpType = GetOpType();

    int RightAnswers = 0, WrongAnswers = 0;

    for (short QuestionNumber = 1; QuestionNumber <= NumberOfQuestions; QuestionNumber++) {
        StQuestion Question = GenerateQuestion(QuestionLevel, OpType);

        cout << "\nQuestion [" << QuestionNumber << "/" << NumberOfQuestions << "]" << endl;
        cout << Question.Number1 << " " << GetOpTypeSymbol(Question.OpType) << " " << Question.Number2 << " = ?" << endl;
        cout << "-------------" << endl;

        cin >> Question.PlayerAnswer;

        if (Question.PlayerAnswer == Question.CorrectAnswer) {
            cout << " Right Answer :-)" << endl;
            system("color 2F");
            RightAnswers++;
        } else {
            cout << " Wrong Answer :-( " << endl;
            cout << "Correct Answer is: " << Question.CorrectAnswer << endl;
            system("color 4F");
            WrongAnswers++;
            cout << "\a";
        }

        ResetColor();
    }

    cout << "\n===== Quiz Finished! =====" << endl;
    cout << "Right Answers  : " << RightAnswers << endl;
    cout << "Wrong Answers  : " << WrongAnswers << endl;
    cout << "Success Rate   : " << (RightAnswers * 100 / NumberOfQuestions) << "%" << endl;
    cout << "You Got " << RightAnswers << " Of " << NumberOfQuestions << endl;
}

int main() {
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}