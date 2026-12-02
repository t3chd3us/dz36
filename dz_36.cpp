#include <iostream>
#include <string>
#include <cstdlib>
#include <climits>
using namespace std;

class MyException {
protected:
    string message;
public:
    MyException(const string& msg) {
        message = msg;
    }
    virtual ~MyException() {}
    virtual void ShowError() const {
        cout << "Помилка: " << message << endl;
    }
};

class InputException : public MyException {
public:
    InputException(const string& msg) : MyException(msg) {}
    void ShowError() const {
        cout << "[InputException] Некоректне введення: " << message << endl;
    }
};

class WidthException : public MyException {
public:
    WidthException(const string& msg) : MyException(msg) {}
    void ShowError() const {
        cout << "[WidthException] Недопустима ширина: " << message << endl;
    }
};

class HeightException : public MyException {
public:
    HeightException(const string& msg) : MyException(msg) {}
    void ShowError() const {
        cout << "[HeightException] Недопустима висота: " << message << endl;
    }
};

class ResizeException : public MyException {
public:
    ResizeException(const string& msg) : MyException(msg) {}
    void ShowError() const {
        cout << "[ResizeException] Неможливо зменшити вдвічі: " << message << endl;
    }
};

class SizeException : public MyException {
public:
    SizeException(const string& msg) : MyException(msg) {}
    void ShowError() const {
        cout << "[SizeException] Некоректний розмір масиву: " << message << endl;
    }
};

class IndexException : public MyException {
public:
    IndexException(const string& msg) : MyException(msg) {}
    void ShowError() const {
        cout << "[IndexException] Індекс виходить за межі масиву: " << message << endl;
    }
};

class MemoryException : public MyException {
public:
    MemoryException(const string& msg) : MyException(msg) {}
    void ShowError() const {
        cout << "[MemoryException] Недостатньо пам'яті: " << message << endl;
    }
};

class Rectangle {
private:
    int Width;
    int Height;
    char Symbol;

public:
    Rectangle(int width, int height, char symbol) {
        if (width <= 0 || width > 10) {
            throw WidthException("ширина " + to_string(width) + " поза діапазоном 1-10");
        }
        if (height <= 0 || height > 10) {
            throw HeightException("висота " + to_string(height) + " поза діапазоном 1-10");
        }
        Width = width;
        Height = height;
        Symbol = symbol;
    }

    void Show() {
        for (int i = 0; i < Height; i++) {
            for (int j = 0; j < Width; j++) {
                cout << Symbol;
            }
            cout << endl;
        }
    }

    void Show_2() {
        if (Width % 2 != 0 || Height % 2 != 0) {
            throw ResizeException("ширина " + to_string(Width) + ", висота " + to_string(Height));
        }
        int halfWidth = Width / 2;
        int halfHeight = Height / 2;
        for (int i = 0; i < halfHeight; i++) {
            for (int j = 0; j < halfWidth; j++) {
                cout << Symbol;
            }
            cout << endl;
        }
    }
};

class RectangleArray {
private:
    Rectangle** items;
    int count;

public:
    RectangleArray(int n) {
        if (n <= 0) {
            throw SizeException("кількість " + to_string(n) + " має бути більшою за нуль");
        }
        try {
            items = new Rectangle*[n];
        } catch (...) {
            throw MemoryException("не вдалося виділити масив з " + to_string(n) + " елементів");
        }
        count = n;
        for (int i = 0; i < count; i++) {
            items[i] = nullptr;
        }
    }

    ~RectangleArray() {
        for (int i = 0; i < count; i++) {
            delete items[i];
        }
        delete[] items;
    }

    int size() {
        return count;
    }

    void create(int index, int width, int height, char symbol) {
        if (index < 0 || index >= count) {
            throw IndexException("індекс " + to_string(index) + ", розмір " + to_string(count));
        }
        Rectangle* r = new Rectangle(width, height, symbol);
        delete items[index];
        items[index] = r;
    }

    void Show() {
        for (int i = 0; i < count; i++) {
            cout << "Прямокутник #" << i << ":" << endl;
            if (items[i] != nullptr) {
                items[i]->Show();
            } else {
                cout << "(не задано)" << endl;
            }
            cout << endl;
        }
    }

    void Show(int index) {
        if (index < 0 || index >= count) {
            throw IndexException("індекс " + to_string(index) + ", допустимо від 0 до " + to_string(count - 1));
        }
        cout << "Прямокутник #" << index << ":" << endl;
        if (items[index] != nullptr) {
            items[index]->Show();
        } else {
            cout << "(не задано)" << endl;
        }
    }

    void Show_2(int index) {
        if (index < 0 || index >= count) {
            throw IndexException("індекс " + to_string(index) + ", допустимо від 0 до " + to_string(count - 1));
        }
        if (items[index] == nullptr) {
            cout << "(не задано)" << endl;
            return;
        }
        cout << "Зменшений прямокутник #" << index << ":" << endl;
        items[index]->Show_2();
    }
};

string readLine() {
    string line;
    if (!getline(cin, line)) {
        exit(0);
    }
    return line;
}

int readInt(const string& prompt) {
    cout << prompt;
    string line = readLine();
    if (line.empty()) {
        throw InputException("порожній рядок");
    }
    char* end = nullptr;
    long value = strtol(line.c_str(), &end, 10);
    if (*end != '\0') {
        throw InputException("'" + line + "' не є цілим числом");
    }
    if (value > INT_MAX || value < INT_MIN) {
        throw InputException("'" + line + "' занадто велике число");
    }
    return static_cast<int>(value);
}

char readSymbol(const string& prompt) {
    cout << prompt;
    string line = readLine();
    if (line.size() != 1) {
        throw InputException("символ має складатися з одного знака");
    }
    return line[0];
}

int main() {
    try {
        int n = readInt("Введіть кількість прямокутників: ");
        RectangleArray arr(n);

        for (int i = 0; i < n; i++) {
            bool created = false;
            while (!created) {
                try {
                    cout << "--- Прямокутник #" << i << " ---" << endl;
                    int w = readInt("Ширина (1-10): ");
                    int h = readInt("Висота (1-10): ");
                    char s = readSymbol("Символ: ");
                    arr.create(i, w, h, s);
                    created = true;
                } catch (const InputException& e) {
                    e.ShowError();
                } catch (const WidthException& e) {
                    e.ShowError();
                } catch (const HeightException& e) {
                    e.ShowError();
                } catch (const MyException& e) {
                    e.ShowError();
                }
            }
        }

        cout << endl << "=== Усі прямокутники ===" << endl;
        arr.Show();

        cout << "=== Зменшення вдвічі ===" << endl;
        for (int i = 0; i < arr.size(); i++) {
            try {
                arr.Show_2(i);
            } catch (const ResizeException& e) {
                e.ShowError();
            }
            cout << endl;
        }

        cout << "=== Виведення за індексом ===" << endl;
        try {
            int index = readInt("Введіть індекс для виведення: ");
            arr.Show(index);
        } catch (const IndexException& e) {
            e.ShowError();
        } catch (const MyException& e) {
            e.ShowError();
        }

        cout << endl << "=== Демонстрація виходу за межі ===" << endl;
        try {
            arr.Show(arr.size() + 5);
        } catch (const MyException& e) {
            e.ShowError();
        }
    } catch (const SizeException& e) {
        e.ShowError();
    } catch (const MemoryException& e) {
        e.ShowError();
    } catch (const MyException& e) {
        e.ShowError();
    }

    return 0;
}
