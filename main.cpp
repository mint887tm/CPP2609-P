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

//문자열이 0이상 정수일때 number저장-true반환
bool parseNumber(const string& text, int& number) {
    //비어있거나 9를 초과하면 잘못된 입력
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

//allowed에 있는 글자 중 하나를 입력할 때까지 다시 물어봄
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
//줄 번호를 입력받아 벡터 위치로 바꿈
//숫자가 아니거나 1~줄 수 범위를 벗어나면 false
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

//줄 번호(1부터)와 내용을 한 줄 출력한다
void printLine(const TextDocument& doc, int index) {
    cout << setw(4) << (index + 1) << " | " << doc.getLine(index) << "\n";
}


//문서를 바꾸는 함수는 참조로 받아 원본 수정
bool saveFile(TextDocument& doc);   //confirmSaveChanges에서 먼저 쓰므로 미리 선언한다

//저장하지 않은 변경 내용이 있으면 저장할지 묻는다
//계속 진행해도 되면 true, 취소했거나 저장하지 못했으면 false를 반환
bool confirmSaveChanges(TextDocument& doc) {
    if (!doc.isModified()) {
        return true;   //바뀐 내용이 없으면 묻지 않는다.
    }

    cout << "저장하지 않은 변경 내용이 있습니다.\n";
    char answer = readChoice("저장할까요? (y: 저장 / n: 저장 안 함 / c: 취소): ", "ync");
    if (answer == 'n') {
        return true;   //변경 내용을 버리고 진행한다.
    }
    if (answer == 'y' && saveFile(doc)) {
        return true;   //저장에 성공했을 때만 진행한다.
    }
    cout << "작업을 취소하고 메뉴로 돌아갑니다.\n";   //'c'를 골랐거나 저장하지 못한 경우
    return false;
}

//1 새문서
void createNewDocument(TextDocument& doc) {
    cout << "\n[새 문서]\n";
    if (!confirmSaveChanges(doc)) {
        return;
    }
    doc.clear();
    cout << "새 문서를 만들었습니다. 4번 메뉴로 내용을 입력하세요.\n";
}

//2 파일열기
void openFile(TextDocument& doc) {
    cout << "\n[파일 열기]\n";
    if (!confirmSaveChanges(doc)) {
        return;
    }
    string name = readTrimmedLine("열 파일 이름 (예: memo.txt): ");
    if (name.empty()) {
        cout << "파일 이름을 입력하지 않아 열기를 취소했습니다.\n";
        return;
    }
    if (!doc.loadFromFile(name)) {
        cout << "'" << name << "' 파일을 열 수 없습니다. 파일 이름과 위치를 확인해 주세요.\n";
        return;
    }
    cout << "'" << name << "' 파일을 열었습니다. (" << doc.getLineCount() << "줄)\n";
}

//3 전체 내용 보기
void showContent(const TextDocument& doc) {
    cout << "\n[전체 내용] " << doc.getDisplayName() << "\n";
    if (doc.isEmpty()) {
        cout << "문서에 내용이 없습니다.\n";
        return;
    }
    cout << "----------------------------------------\n";
    for (int i = 0; i < doc.getLineCount(); i++) {
        printLine(doc, i);
    }
    cout << "----------------------------------------\n";
    cout << "총 " << doc.getLineCount() << "줄\n";
}

//4 새 줄 추가(문서 마지막에 한줄만 추가)
void appendLine(TextDocument& doc) {
    cout << "\n[새 줄 추가]\n";
    string text = readLine("추가할 내용: ");   //빈 줄도 문서의 한 줄이므로 그대로 추가
    doc.addLine(text);
    if (text.empty()) {
        cout << doc.getLineCount() << "번 줄에 빈 줄을 추가했습니다.\n";
    } else {
        cout << doc.getLineCount() << "번 줄에 추가했습니다.\n";
    }
}
//5 줄 수정
void editLine(TextDocument& doc) {
    cout << "\n[줄 수정]\n";
    if (doc.isEmpty()) {
        cout << "문서에 내용이 없습니다.\n";
        return;
    }
    int index;
    if (!readLineIndex(doc, "수정할 줄 번호", index)) {
        return;   // 잘못된 번호면 수정하지 않는다.
    }
    cout << "현재 내용: " << doc.getLine(index) << "\n";
    string text = readLine("새 내용  : ");
    doc.setLine(index, text);
    cout << (index + 1) << "번 줄을 수정했습니다.\n";
}

//6 줄 삭제
void deleteLine(TextDocument& doc) {
    cout << "\n[줄 삭제]\n";
    if (doc.isEmpty()) {
        cout << "문서에 내용이 없습니다.\n";
        return;
    }
    int index;
    if (!readLineIndex(doc, "삭제할 줄 번호", index)) {
        return;   // 잘못된 번호면 삭제하지 않는다.
    }
    string removed = doc.getLine(index);   // 지우기 전에 내용을 복사해 둔다.
    doc.removeLine(index);
    cout << (index + 1) << "번 줄을 삭제했습니다. (삭제한 내용: " << removed << ")\n";
}

//7 문자열 검색 (검색어가 포함된 줄 번호와 내용 출력, 대소문자 구분)
void searchText(const TextDocument& doc) {
    cout << "\n[문자열 검색]\n";
    if (doc.isEmpty()) {
        cout << "문서에 내용이 없습니다.\n";
        return;
    }
    string keyword = readLine("검색어: ");
    if (keyword.empty()) {
        cout << "검색어를 입력해 주세요.\n";
        return;
    }

    int foundLines = 0;   // 검색어가 들어 있는 줄 수
    int foundCount = 0;   // 검색어가 나온 전체 횟수
    for (int i = 0; i < doc.getLineCount(); i++) {
        int count = doc.countInLine(i, keyword);
        if (count > 0) {
            printLine(doc, i);
            foundLines++;
            foundCount += count;
        }
    }

    if (foundLines == 0) {
        cout << "검색 결과가 없습니다.\n";
    } else {
        cout << "----------------------------------------\n";
        cout << "검색 결과: " << foundLines << "개 줄, " << foundCount << "곳\n";
    }
}

//8 문자열 바꾸기 (문서 전체에서 찾을 문자열을 새 문자열로 바꾼다.)
void replaceText(TextDocument& doc) {
    cout << "\n[문자열 바꾸기]\n";
    if (doc.isEmpty()) {
        cout << "문서에 내용이 없습니다.\n";
        return;
    }
    string from = readLine("찾을 문자열: ");
    if (from.empty()) {
        // 빈 문자열은 모든 위치에서 찾아져 끝없이 바꾸게 되므로 실행을 거부한다.
        cout << "찾을 문자열이 비어 있어 바꾸기를 실행하지 않습니다.\n";
        return;
    }
    string to = readLine("새 문자열 (비워 두면 찾은 문자열을 지웁니다): ");

    int changedLines = 0;   // 내용이 바뀐 줄 수
    int changedCount = 0;   // 바꾼 전체 횟수
    for (int i = 0; i < doc.getLineCount(); i++) {
        int count = doc.replaceInLine(i, from, to);
        if (count > 0) {
            printLine(doc, i);   // 바뀐 줄을 바로 보여 준다.
            changedLines++;
            changedCount += count;
        }
    }

    if (changedCount == 0) {
        cout << "검색 결과가 없어 바꾼 내용이 없습니다.\n";
    } else {
        cout << "----------------------------------------\n";
        cout << changedLines << "개 줄에서 " << changedCount << "곳을 바꿨습니다.\n";
    }
}

//9 파일 저장 (성공하면 true를 반환한다.)
bool saveFile(TextDocument& doc) {
    cout << "\n[파일 저장]\n";
    string name;
    if (doc.getFileName().empty()) {
        name = readTrimmedLine("저장할 파일 이름 (예: memo.txt): ");
        if (name.empty()) {
            cout << "파일 이름을 입력하지 않아 저장을 취소했습니다.\n";
            return false;
        }
    } else {
        // 이미 이름이 있으면 Enter만 눌러 같은 파일에 저장하고, 새 이름을 쓰면 다른 파일로 저장한다.
        name = readTrimmedLine("저장할 파일 이름 (Enter: " + doc.getFileName() + "): ");
        if (name.empty()) {
            name = doc.getFileName();
        }
    }

    // 지금 문서가 아닌 다른 파일이 이미 있으면 덮어쓰기 전에 한 번 더 확인한다.


    if (!doc.saveToFile(name)) {
        // 저장에 실패하면 성공했다고 표시하지 않는다.
    }
}