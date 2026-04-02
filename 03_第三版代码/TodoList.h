#pragma once // 极其重要：防止这个头文件被重复包含报错
#include <vector>
#include <string>

// 纯粹的数据处理类
class TodoList {
private:
    std::vector<std::string> tasks;      // 核心数据：任务数组
    const std::string filename = "tasks.txt"; // 文件名

public:
    // 1. 获取任务数量
    size_t getTaskCount() const;

    // 2. 获取整个任务列表
    std::vector<std::string> getTasks() const;

    // 3. 添加任务
    void addTask(const std::string& task);

    // 4. 删除任务 (返回是否成功)
    bool removeTask(size_t index);

    // 5. 保存到文件 (返回是否成功)
    bool saveToFile() const;

    // 6. 从文件加载 (返回加载条数，-1表示失败)
    int loadFromFile();

    // 7. 读取文件原始内容 (用于查看文件内容功能)
    std::vector<std::string> getRawFileContent() const;
};