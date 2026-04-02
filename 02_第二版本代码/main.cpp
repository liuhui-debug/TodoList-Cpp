#include <iostream>
#include <string>
#include <vector>
#include <fstream>  // 包含文件读写功能需要的库

using namespace std;

// ================= 函数声明 =================
// 主菜单相关
void PrintMenu();
void Addtasks(vector<string>& Tasks);
void View_Tasks(const vector<string>& Tasks); // 查看不修改数据，加上 const 更安全
void DeleteTask(vector<string>& Tasks);

// 文件操作二级菜单相关
void FileOperations(vector<string>& Tasks);
void SaveTasksToFile(const vector<string>& Tasks); // 保存不修改数据，加 const
void LoadTasksFromFile(vector<string>& Tasks);
void ViewFileContent();


// ================= 主函数 =================
int main()
{
    cout << "======= 简易待办事项列表 =======" << endl;

    // 创建一个任务容器
    vector<string> Tasks;
    int choice{};
    bool isRunning = true;

    // 主循环开始
    while (isRunning) {
        PrintMenu();
        cout << "请输入操作：";
        cin >> choice;

        // 【终极防呆机制】：如果用户在菜单输入了字母，防止程序死循环崩溃
        if (cin.fail()) {
            cin.clear();             // 清除错误状态
            cin.ignore(10000, '\n'); // 清空输入缓冲区里的垃圾字符
            cout << "❌ 无效输入，请输入数字！\n" << endl;
            continue;                // 直接跳过下面代码，重新进入循环打印菜单
        }

        // 正常输入数字后，吃掉残留的回车符，防止影响后续的 getline
        cin.ignore(10000, '\n');

        switch (choice) {
        case 1:
            Addtasks(Tasks);
            break;
        case 2:
            View_Tasks(Tasks);
            break;
        case 3:
            DeleteTask(Tasks);
            break;
        case 4:
            FileOperations(Tasks); // 进入文件操作二级菜单
            break;
        case 5:
            cout << "退出程序，再见！" << endl;
            isRunning = false;
            break;
        default:
            cout << "❌ 无效选择，请重新输入（1-5）！\n" << endl;
            break;
        }
    }
    return 0;
}


// ================= 核心功能实现 =================

// 打印主菜单
void PrintMenu() {
    cout << "\n---- 主菜单 ----" << endl;
    cout << "1. 添加任务" << endl;
    cout << "2. 查看所有任务" << endl;
    cout << "3. 删除任务" << endl;
    cout << "4. 文件操作 (保存/加载)" << endl;
    cout << "5. 退出程序" << endl;
    cout << "请选择操作（1--5）：" << endl;
}

// 01 添加任务
void Addtasks(vector<string>& Tasks) {
    cout << "请输入事项: ";
    string tasks;
    getline(cin, tasks); // 读取包含空格的一整行

    if (!tasks.empty()) {
        Tasks.push_back(tasks);
        cout << "✅ 任务添加成功！\n" << endl;
    }
    else {
        cout << "❌ 任务内容不能为空！\n" << endl;
    }
}

// 02 查看任务列表
void View_Tasks(const vector<string>& Tasks) {
    cout << "\n========== 当前任务列表 ==========" << endl;
    if (Tasks.empty()) {
        cout << "（当前没有任何任务，去添加一些吧！）" << endl;
    }
    else {
        for (size_t i = 0; i < Tasks.size(); ++i) {
            cout << "  " << i + 1 << ". " << Tasks[i] << endl;
        }
    }
    cout << "==================================\n" << endl;
}

// 03 删除任务
void DeleteTask(vector<string>& Tasks) {
    // 1. 先打印出来给用户看
    View_Tasks(Tasks);

    // 2. 如果没任务，直接返回
    if (Tasks.empty()) {
        cout << "❌ 列表为空，无法执行删除操作！\n" << endl;
        return;
    }

    size_t num = 0;
    cout << "请输入需要删除的事项编号（输入 0 取消）：";
    cin >> num;

    // 防瞎输入机制
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "❌ 错误：请输入有效的数字！\n" << endl;
        return;
    }
    cin.ignore(10000, '\n');

    // 增加一个“取消删除”的人性化功能
    if (num == 0) {
        cout << "已取消删除。\n" << endl;
        return;
    }

    // 3. 检查数字范围对不对
    if (num >= 1 && num <= Tasks.size()) {
        // 保存名字 -> 删除 -> 提示
        string removedTask = Tasks[num - 1];
        Tasks.erase(Tasks.begin() + num - 1);
        cout << "✅ 事项 [" << removedTask << "] 已成功删除！\n" << endl;
    }
    else {
        cout << "❌ 找不到这个编号的任务，请看清列表再输入哦！\n" << endl;
    }
}


// ================= 文件操作二级菜单实现 =================

void FileOperations(vector<string>& Tasks) {
    bool isFileMenuRunning = true;
    int choice = 0;

    while (isFileMenuRunning) {
        cout << "\n---- 文件操作 ----" << endl;
        cout << "1. 保存任务到文件" << endl;
        cout << "2. 从文件加载任务" << endl;
        cout << "3. 查看文件内容 (tasks.txt)" << endl;
        cout << "4. 返回主菜单" << endl;
        cout << "请选择操作（1--4）：";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "❌ 请输入有效的数字！\n";
            continue;
        }
        cin.ignore(10000, '\n');

        switch (choice) {
        case 1:
            SaveTasksToFile(Tasks);
            break;
        case 2:
            LoadTasksFromFile(Tasks);
            break;
        case 3:
            ViewFileContent();
            break;
        case 4:
            cout << "正在返回主菜单...\n";
            isFileMenuRunning = false; // 退出二级循环，回到主循环
            break;
        default:
            cout << "❌ 无效选择，请重新输入！\n";
            break;
        }
    }
}

// 04-1 保存任务到文件
void SaveTasksToFile(const vector<string>& Tasks) {
    // 创建一个向文件输出的管道，文件名为 tasks.txt
    // 如果文件不存在，它会自动创建；如果存在，会清空重写
    ofstream outFile("tasks.txt");

    if (!outFile.is_open()) {// 检查文件是否成功打开
        cout << "❌ 文件打开失败，无法保存！" << endl;
        return;
    }
    // 遍历任务列表，把每一个任务写进文件，并加上换行符
    for (const auto& task : Tasks) {
        outFile << task << endl;
    }

    outFile.close();
    cout << "✅ 成功保存 " << Tasks.size() << " 个任务到文件中！\n";
}

// 04-2 从文件加载任务
void LoadTasksFromFile(vector<string>& Tasks) {
    // 创建一个从文件读取的管道
    ifstream inFile("tasks.txt");

    if (!inFile.is_open()) {
        cout << "❌ 找不到文件 (可能还没保存过任务，或者文件被删除了)！" << endl;
        return;
    }

    Tasks.clear(); // 清空当前内存里的旧数据，防止数据重复叠加

     // getline(inFile, line) 的意思是：只要还能从文件里读出一行文字，就一直循环
    string line;
    while (getline(inFile, line)) {
        Tasks.push_back(line);
    }

    inFile.close();
    cout << "✅ 成功从文件加载了 " << Tasks.size() << " 个任务！\n";
}

// 04-3 查看文件内容（纯查看，不加载到程序里）
void ViewFileContent() {
    ifstream inFile("tasks.txt");

    if (!inFile.is_open()) {
        cout << "❌ 找不到文件！" << endl;
        return;
    }

    cout << "\n========== 文件[tasks.txt]的真实内容 ==========" << endl;
    string line;
    bool isEmpty = true;

    while (getline(inFile, line)) {
        cout << line << endl; // 直接打印到屏幕，不存进 vector
        isEmpty = false;
    }

    if (isEmpty) {
        cout << "(文件是空的)" << endl;
    }
    cout << "===============================================\n";

    inFile.close();
}