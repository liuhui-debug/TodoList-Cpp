#include "TodoList.h" // 必须包含自己的头文件
#include <fstream>

using namespace std;

// 实现获取数量
size_t TodoList::getTaskCount() const {
    return tasks.size();
}

// 实现获取列表
vector<string> TodoList::getTasks() const {
    return tasks;
}

// 实现添加
void TodoList::addTask(const string& task) {
    tasks.push_back(task);
}

// 实现删除
bool TodoList::removeTask(size_t index) {
    if (index >= 1 && index <= tasks.size()) {
        tasks.erase(tasks.begin() + index - 1);
        return true;
    }
    return false;
}

// 实现保存
bool TodoList::saveToFile() const {
    ofstream outFile(filename);
    if (!outFile.is_open()) return false;

    for (const auto& task : tasks) {
        outFile << task << endl;
    }
    outFile.close();
    return true;
}

// 实现加载
int TodoList::loadFromFile() {
    ifstream inFile(filename);
    if (!inFile.is_open()) return -1;

    tasks.clear();
    string line;
    while (getline(inFile, line)) {
        tasks.push_back(line);
    }
    inFile.close();
    return tasks.size();
}

// 实现读取文件原始内容
vector<string> TodoList::getRawFileContent() const {
    vector<string> content;
    ifstream inFile(filename);
    if (!inFile.is_open()) return content; // 返回空容器

    string line;
    while (getline(inFile, line)) {
        content.push_back(line);
    }
    inFile.close();
    return content;
}