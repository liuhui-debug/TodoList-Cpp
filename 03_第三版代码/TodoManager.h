#pragma once
#include "TodoList.h" // 因为要用到 TodoList，所以必须包含它

class TodoManager {
private:
    TodoList list;     // 关键：Manager 内部拥有一个 TodoList 员工！
    bool isRunning;    // 控制主循环运行

    // 私有工具函数
    void clearInput();

    // 私有界面交互函数 (不对外公开，只能内部自己调用)
    void printMainMenu();
    void handleMainMenu();
    void uiAddTask();
    void uiViewTasks();
    void uiDeleteTask();
    void uiFileOperations();

public:
    // 构造函数：初始化状态
    TodoManager();

    // 唯一公开的方法：启动整个程序
    void run();
};