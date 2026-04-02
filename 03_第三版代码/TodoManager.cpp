#include "TodoManager.h"
#include <iostream>

using namespace std;

// 构造函数实现
TodoManager::TodoManager() {
    isRunning = true;
}

// 清理输入流工具
void TodoManager::clearInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}

// 核心运行逻辑
void TodoManager::run() {
    cout << "======= 简易待办事项列表 (专业多文件OOP版) =======" << endl;

    // 启动时自动加载
    int loaded = list.loadFromFile();
    if (loaded > 0) cout << "✨ 自动恢复了 " << loaded << " 个历史任务！\n";

    while (isRunning) {
        printMainMenu();
        handleMainMenu();
    }
}

// 打印主菜单
void TodoManager::printMainMenu() {
    cout << "\n---- 主菜单 ----" << endl;
    cout << "1. 添加任务\n2. 查看所有任务\n3. 删除任务\n4. 文件操作\n5. 退出程序" << endl;
    cout << "请选择操作（1--5）：";
}

// 处理主菜单输入
void TodoManager::handleMainMenu() {
    int choice;
    cin >> choice;

    if (cin.fail()) {
        clearInput();
        cout << "❌ 无效输入，请输入数字！\n";
        return;
    }
    clearInput();

    switch (choice) {
    case 1: uiAddTask(); break;
    case 2: uiViewTasks(); break;
    case 3: uiDeleteTask(); break;
    case 4: uiFileOperations(); break;
    case 5:
        list.saveToFile(); // 退出前自动保存！
        cout << "💾 数据已自动保存。退出程序，再见！\n";
        isRunning = false;
        break;
    default: cout << "❌ 无效选择！\n"; break;
    }
}

// 添加任务 UI
void TodoManager::uiAddTask() {
    cout << "请输入事项: ";
    string task;
    getline(cin, task);
    if (!task.empty()) {
        list.addTask(task); // 指挥底层员工干活
        cout << "✅ 任务添加成功！\n";
    }
    else {
        cout << "❌ 任务内容不能为空！\n";
    }
}

// 查看任务 UI
void TodoManager::uiViewTasks() {
    vector<string> tasks = list.getTasks(); // 从底层员工那里拿数据
    cout << "\n========== 当前任务列表 ==========" << endl;
    if (tasks.empty()) {
        cout << "（当前没有任何任务）" << endl;
    }
    else {
        for (size_t i = 0; i < tasks.size(); ++i) {
            cout << "  " << i + 1 << ". " << tasks[i] << endl;
        }
    }
    cout << "==================================\n";
}

// 删除任务 UI
void TodoManager::uiDeleteTask() {
    uiViewTasks();
    if (list.getTaskCount() == 0) return;

    cout << "请输入需要删除的事项编号（输入 0 取消）：";
    size_t num;
    cin >> num;

    if (cin.fail()) {
        clearInput();
        cout << "❌ 错误：请输入有效的数字！\n";
        return;
    }
    clearInput();

    if (num == 0) {
        cout << "已取消删除。\n";
        return;
    }

    if (list.removeTask(num)) {
        cout << "✅ 删除成功！\n";
    }
    else {
        cout << "❌ 找不到该编号的任务！\n";
    }
}

// 文件操作二级菜单 UI
void TodoManager::uiFileOperations() {
    bool inMenu = true;
    while (inMenu) {
        cout << "\n---- 文件操作 ----\n1. 保存任务\n2. 加载任务\n3. 查看文件(tasks.txt)\n4. 返回\n请选择：";
        int choice;
        cin >> choice;

        if (cin.fail()) {
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
        case 1:
            if (list.saveToFile()) cout << "✅ 保存成功！\n";
            else cout << "❌ 保存失败！\n";
            break;
        case 2:
            if (list.loadFromFile() != -1) cout << "✅ 加载成功！\n";
            else cout << "❌ 找不到文件！\n";
            break;
        case 3: {
            vector<string> content = list.getRawFileContent();
            cout << "\n========== tasks.txt ==========\n";
            if (content.empty()) cout << "(文件为空或不存在)\n";
            else for (const auto& line : content) cout << line << endl;
            cout << "===============================\n";
            break;
        }
        case 4: inMenu = false; break;
        default: cout << "❌ 无效选择。\n"; break;
        }
    }
}