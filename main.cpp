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
