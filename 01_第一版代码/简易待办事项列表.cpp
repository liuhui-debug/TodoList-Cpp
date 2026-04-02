#include <iostream>
#include <string>
#include <vector>

using namespace std;

// 函数声明
//添加任务
void Addtasks(vector<string>& Tasks);
//打印任务
void View_Tasks(vector<string>& Tasks);
//删除任务
void DeleteTask(vector<string>& Tasks);
void PrintMenu(); // 名字改成了 PrintMenu 更合理

int main()
{
    cout << "=======简易待办事项列表========" << endl;

    //创建一个任务容器
    vector<string> Tasks;
    int choice{};
    bool isRunning = true;

    // while 循环开始
    while (isRunning) {
        PrintMenu(); // 每次循环都打印一次菜单
        cout << "请输入操作：";
        cin >> choice;

        // 关键修复：清除 cin 留在缓冲区的换行符，防止后面的 getline 出错
        cin.ignore();

        switch (choice) {
        case 1:
            Addtasks(Tasks);
            break;

        case 2: // 把查看任务的选项加进来
            View_Tasks(Tasks);
            break;

        case 3:
            DeleteTask(Tasks);
            break;

        case 4:
            cout << "退出程序，再见！" << endl;
            isRunning = false;
            break;

        default:
            cout << "无效选择，请重新输入！\n" << endl;
            break;
        }
    }
    return 0;
}

// 打印主菜单
void PrintMenu() {
    cout << "\n----主菜单----" << endl;
    cout << "1.添加任务" << endl;
    cout << "2.查看所有任务" << endl;
    cout << "3.删除任务" << endl;
    cout << "4.退出程序" << endl;
    cout << "请选择操作（1--4）：" << endl;
}

// 01 添加任务
void Addtasks(vector<string>& Tasks) {
    cout << "请输入事项: ";
    string tasks;
    getline(cin, tasks); // 现在可以正常读取整行带空格的字符串了

    if (!tasks.empty()) {
        Tasks.push_back(tasks);
        cout << "任务添加成功！\n" << endl;
    }
    else {
        cout << " 任务内容不能为空！\n" << endl;
    }
}

// 02 查看任务列表
void View_Tasks(vector<string>& Tasks) {
    cout << "\n========== 当前任务列表 ==========" << endl;
    if (Tasks.empty()) {
        cout << "当前没有任务，去添加一些吧！" << endl;
    }
    else {
        for (size_t i = 0; i < Tasks.size(); ++i) {
            cout << i + 1 << ". " << Tasks[i] << endl;
        }
    }
    cout << "==================================\n" << endl;
}

void DeleteTask(vector<string>& Tasks) {
    // 首先进入到这个内务列表里面
    View_Tasks(Tasks);

    // 判断是否有任务
    if (Tasks.empty()) {
        cout << "❌ 当前没有任务，无法删除！\n" << endl;
        return; // 直接退出函数
    }

    size_t num = 0;
    cout << "请输入需要删除的事项编号：";
    cin >> num;

    // 检查输入的编号是否有效 (防瞎输入机制)
    if (cin.fail()) {
        cin.clear(); // 恢复 cin 状态
        cin.ignore(10000, '\n'); // 霸气地清理掉缓冲区里所有的垃圾字符，直到遇到回车
        cout << "❌ 错误：请输入有效的数字！\n" << endl;
        return;
    }

    cin.ignore(10000, '\n'); // 清理正常输入后的回车符

    // 检查数字范围对不对
    if (num >= 1 && num <= Tasks.size()) {
        // 保存名字 -> 删除 -> 提示
        string removedTask = Tasks[num - 1];//手指往后移动。假设你要删第 2 个任务（人类的 2，计算机的 1），手指就从 begin() 往后移动 1 步。

        Tasks.erase(Tasks.begin() + num - 1);
        cout << "✅ 事项 [" << removedTask << "] 已成功删除！\n" << endl;
    }
    else {
        // 如果用户输入的数字太大或太小
        cout << "❌ 找不到这个编号的任务，请看清列表再输入哦！\n" << endl;
    }

    cout << "==================================\n" << endl;
}