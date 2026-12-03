// 문서 데이터와 파일 입출력

#include "TextEdit.h"
#include <fstream>

using namespace std;

//비어있는 새 문서로 시작
TextDocument::TextDocument() : modified(false) {
}

//조회
int TextDocument::getLineCount() const {
    return static_cast<int>(lines.size());
}

bool TextDocument::isEmpty() const {
    return lines.empty();
}

bool TextDocument::isValidIndex(int index) const {
    return index >= 0 && index < getLineCount();
}

const string& TextDocument::getLine(int index) const {
    // 줄 번호 확인은 호출하는 쪽에서 먼저 한다. 그래도 범위를 벗어나면 at()이 예외를 발생시킨다.
    return lines.at(index);
}

//모든 줄의 길이 더함
int TextDocument::getCharCount() const {
    int total = 0;
    for (const string& line : lines) {
        total += static_cast<int>(line.size());
    }
    return total;
}
//index 줄 keyword가 몇 번 나오는지 센다
int TextDocument::countInLine(int index, const string& keyword) const {
    if (keyword.empty() || !isValidIndex(index)) {
        return 0;
    }
    const string& line = lines[index];
    int count = 0;
    size_t pos = line.find(keyword);
    while (pos != string::npos) {
        count++;
        pos = line.find(keyword, pos + keyword.size());   // 찾은 부분 바로 뒤부터 이어서 찾는다.
    }
    return count;
}

string TextDocument::getFileName() const {
    return fileName;
}

string TextDocument::getDisplayName() const {
    if (fileName.empty()) {
        return "제목 없음";
    }
    return fileName;
}

bool TextDocument::isModified() const {
    return modified;
}

bool TextDocument::isModified() const {
    return modified;
}

string TextDocument::getStatusText() const {
    return modified ? "수정됨" : "저장됨";
}

//편집
//비어있는 새 문서 초기화
void TextDocument::clear() {
    lines.clear();
    fileName = "";
    modified = false;
}

void TextDocument::addLine(const string& text) {
    lines.push_back(text);
    modified = true;
}

bool TextDocument::setLine(int index, const string& text) {
    if (!isValidIndex(index)) {
        return false;
    }
    lines[index] = text;
    modified = true;
    return true;
}

bool TextDocument::removeLine(int index) {
    if (!isValidIndex(index)) {
        return false;
    }
    lines.erase(lines.begin() + index);   //뒤에 있던 줄들은 한 칸씩 앞으로 당겨진다.
    modified = true;
    return true;
}

// index번째 줄에 있는 from을 모두 to로 바꾸고, 바꾼 횟수를 반환한다.
int TextDocument::replaceInLine(int index, const string& from, const string& to) {
    // from이 빈 문자열이면 모든 위치에서 찾아져 끝없이 바꾸게 되므로 실행하지 않는다.
    if (from.empty() || !isValidIndex(index)) {
        return 0;
    }
    string& line = lines[index];   // 원본 줄을 직접 바꾸기 위해 참조로 받는다.
    int count = 0;
    size_t pos = line.find(from);
    while (pos != string::npos) {
        line.replace(pos, from.size(), to);
        count++;
        // 새로 넣은 문자열(to) 바로 뒤부터 다시 찾는다.
        // to 안에 from이 들어 있어도(예: "a" → "aa") 같은 곳을 끝없이 다시 바꾸지 않는다.
        pos = line.find(from, pos + to.size());
    }
    if (count > 0) {
        modified = true;
    }
    return count;
}