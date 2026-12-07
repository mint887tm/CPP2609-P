#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <cstdlib>
#include "TextEdit.h"
using namespace std;

//입출력함수
//문자열 앞뒤의 공백을 제거한다.
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// 안내 문구를 출력하고 한 줄 전체를 입력받는다. (getline을 써서 공백이 들어간 내용도 받는다.)
// 줄 내용과 검색어는 앞뒤 공백(들여쓰기 등)도 의미가 있으므로 지우지 않는다.
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        // 입력이 끝나면(Ctrl+Z, Ctrl+D 등) 메뉴가 무한 반복되지 않도록 종료한다.
        cout << "\n입력이 종료되어 프로그램을 마칩니다.\n";
        exit(0);
    }
    return line;
}

// 앞뒤 공백을 지운 한 줄 입력 (메뉴 번호, 줄 번호, 파일 이름, y/n 대답용)
string readTrimmedLine(const string& prompt) {
    return trim(readLine(prompt));
}

// 문자열이 0 이상의 정수이면 number에 저장하고 true를 반환한다.
bool parseNumber(const string& text, int& number) {
    // 비어 있거나 9자리를 넘으면(int 범위 초과 가능) 잘못된 입력으로 본다.
    if (text.empty() || text.size() > 9) {
        return false;
    }
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    number = stoi(text);
    return true;
}

// allowed에 있는 글자(예: "yn") 중 하나를 입력할 때까지 다시 묻는다. (대소문자 구분 없음)
char readChoice(const string& prompt, const string& allowed) {
    while (true) {
        string answer = readTrimmedLine(prompt);
        if (answer.size() == 1) {
            char ch = static_cast<char>(tolower(static_cast<unsigned char>(answer[0])));
            if (allowed.find(ch) != string::npos) {
                return ch;
            }
        }
        cout << "괄호 안에 있는 글자 중 하나를 입력해 주세요.\n";
    }
}
// 줄 번호를 입력받아 벡터 위치(index)로 바꾼다.
// 사용자에게는 1부터 보이고 벡터는 0부터 세므로, 입력한 번호에서 1을 뺀다.
// 숫자가 아니거나 1~줄 수 범위를 벗어나면 안내하고 false를 반환한다.
bool readLineIndex(const TextDocument& doc, const string& prompt, int& index) {
    int count = doc.getLineCount();
    string input = readTrimmedLine(prompt + " (1~" + to_string(count) + "): ");
    int number;
    if (!parseNumber(input, number) || number < 1 || number > count) {
        cout << "잘못된 줄 번호입니다. 1~" << count << " 사이의 번호를 입력해 주세요.\n";
        return false;
    }
    index = number - 1;
    return true;
}

// 줄 번호(1부터)와 내용을 한 줄 출력한다.   예)    1 | 안녕하세요
void printLine(const TextDocument& doc, int index) {
    cout << setw(4) << (index + 1) << " | " << doc.getLine(index) << "\n";
}

// ============================================================
// 기능 함수
// - 문서를 바꾸는 함수는 TextDocument&(참조)로 받아 원본 문서를 수정한다.
// - 내용을 보여 주기만 하는 함수는 const TextDocument&로 받아 실수로 바꾸지 않게 한다.
// ============================================================

bool saveFile(TextDocument& doc);   // 아래 confirmSaveChanges()에서 먼저 쓰므로 미리 선언한다.

// 저장하지 않은 변경 내용이 있으면 저장할지 묻는다. (새 문서·파일 열기·종료 전에 호출)
// 계속 진행해도 되면 true, 취소했거나 저장하지 못했으면 false를 반환한다.
bool confirmSaveChanges(TextDocument& doc) {
    if (!doc.isModified()) {
        return true;   // 바뀐 내용이 없으면 묻지 않는다.
    }

    cout << "저장하지 않은 변경 내용이 있습니다.\n";
    char answer = readChoice("저장할까요? (y: 저장 / n: 저장 안 함 / c: 취소): ", "ync");
    if (answer == 'n') {
        return true;   // 변경 내용을 버리고 진행한다.
    }
    if (answer == 'y' && saveFile(doc)) {
        return true;   // 저장에 성공했을 때만 진행한다.
    }
    cout << "작업을 취소하고 메뉴로 돌아갑니다.\n";   // 'c'를 골랐거나 저장하지 못한 경우
    return false;
}
