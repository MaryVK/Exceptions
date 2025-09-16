#include <iostream>
#include <Windows.h>
#include <stdexcept>
#include <fstream>
#include <string>

using namespace std;

//    1

int toInt(const string& s) {
    if (s.length() == 0) {
        throw invalid_argument("Строка пуста");
    }

    int start = 1;

    for (int i = start; i < s.length(); i++) {
        if (s[i] <= 48 || s[i] >= 57) {
            throw invalid_argument("Строка -  не число");
        }
    }
}

//   2

int process() {
    try {
        throw runtime_error("Ошибка во время выполнения");
    }
    catch (exception& e) {
        ofstream os("open.txt", ios::app);

        if (!os) {
            cerr << "Ошибка записи в файл" << endl;
            return 1;
        }

        os << e.what() << endl;
        os.close();
        throw;
   }
}

//   3

void password(const string& pass) {
    if (pass.length() < 8) {
        throw invalid_argument("Пароль должен быть не меньше 8 символов !");
    }

    bool digit = false;

    for (int i = 0; i < pass.length(); i++) {
        if (pass[i] >= 48 && pass[i] <= 57) {
            digit = true;
            break;
        }
    }
    if (!digit) {
        throw invalid_argument("Пароль должен содержать хотя бы 1 цифру");
    }
}

//   4

class AgeException : public exception {
private:
    int age;
    string message;
public:
    AgeException(int a) : age(a) { 
        message = "Возраст " + to_string(age) + " входит в ограничение 18+";
    }

    const char* what() const noexcept override {
        return message.c_str();    // из string в const char* , т.к what() ожидает const char*
    }

    static void vote(string candidate, int age) {  // static - чтобы не создавать экземпляр класса, вызову через класс
        if (age < 18) {
            throw AgeException(age);    // моё собственное исключение
        }
        cout << "Голос отдан за " << candidate << endl;
    }
};





int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    //   1

    

    try {
        string input;
        cout << "Введите строку" << endl;
        cin >> input;

        toInt(input);
        cout << "Это число" << endl;
    }
    catch (invalid_argument& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
    catch (range_error& e) {
        cerr << "Ошибка выходит за границы int" << endl;
    }

    //   2

    try {
        process();
    }
    catch (exception& e) {
        cout << "Словили исключение в main: " << e.what() << endl;
    }

    //   3

    try {
        string pass;
        cout << "введите пароль: " << endl;
        cin >> pass;

        password(pass);
        cout << "проверка пароля пройдена ! проблем не обнаружено !" << endl;
    }
    catch (exception& e) {
        cerr << "ошибка: " << e.what() << endl;
    }

    //   4

    try {
        string candidate;
        int age;

        cout << "Введите имя кандидата: " << endl;
        cin >> candidate;

        cout << "Введите Ваш возраст: " << endl;
        cin >> age;

        AgeException::vote(candidate, age);
    }
    catch (const AgeException& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
}

