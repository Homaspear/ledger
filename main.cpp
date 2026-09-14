#include<iostream>
#include<string>
#include<fstream>
#include<vector>
#include<ctime>
#include<sstream>
#include<iomanip>

// 数据结构
struct Record
{
    std::string timestamp;
    std::string type;
    int amount;
    std::string note;
};

// 工具函数
std::string getCurrentDate()
{
    time_t now = time(0);
    tm* ltm = localtime(&now);

    std::stringstream ss;
    ss << 1900 + ltm -> tm_year << '-';
    ss << std::setw(2) << std::setfill('0') << 1 + ltm -> tm_mon << '-';
    ss << std::setw(2) << std::setfill('0') << ltm -> tm_mday;

    return ss.str();
}

// 核心功能函数
// 添加一条记录到文件
void addRecord(const std::string& note, int amount, const std::string& type)
{
    std::string date = getCurrentDate();

    std::ofstream file("data.ledger", std::ios::app);
    if (!file.is_open())
    {
        std::cout << "文件打开失败！" << std::endl;
        return;
    }

    file << date << '|' << type << '|' << amount << '|' << note << '\n';
    file.close();

    std::cout << "添加成功！" << std::endl;
}

//列出所有记录
void listRecords()
{
    std::ifstream file("data.ledger", std::ios::in);
    if (!file.is_open())
    {
        std::cout << "暂无记录！" << std::endl;
        return;
    }

    std::string line;
    int count = 1;
    while(std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string date, type, amountStr, note;

        std::getline(ss, date, '|');
        std::getline(ss, type, '|');
        std::getline(ss, amountStr, '|');
        std::getline(ss, note, '|');

        std::cout << "[" << count << "] " 
                  << date << " | " << type << " | "
                  << note << " | " << amountStr << "元" << std::endl;

        count++;
    }

    file.close();
}

// 删除一条记录
void deleteRecord(int targetLine)
{
    std::ifstream fileRead("data.ledger", std::ios::in);
    if (!fileRead.is_open())
    {
        std::cout << "原文件打开失败！" << std::endl;
        return;
    }

    std::ofstream fileWrite("temp.ledger", std::ios::out);
    if (!fileWrite.is_open())
    {
        std::cout << "临时文件打开失败！" << std::endl;
        return;
    }

    int count = 1;
    std::string line;

    while(std::getline(fileRead, line))
    {
        if (count == targetLine)
        {
            count++;
            continue;
        }

        count++;
        
        fileWrite << line << '\n';
    }

    fileRead.close();
    fileWrite.close();

    std::remove("data.ledger");
    std::rename("temp.ledger", "data.ledger");

    std::cout << "删除成功！" << std::endl;
}

// 月度统计
void showSummary()
{
    std::string currentMonth = getCurrentDate().substr(0, 7); // 获取当前年月，格式为 YYYY-MM

    std::ifstream file("data.ledger", std::ios::in);
    if (!file.is_open())
    {
        std::cout << "暂无记录！" << std::endl;
        return;
    }

    std::string line;
    int totalIncome = 0, totalExpense = 0;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string date, type, amount, note;

        std::getline(ss, date, '|');
        std::getline(ss, type, '|');
        std::getline(ss, amount, '|');
        std::getline(ss, note, '|');

        std::string recordMonth = date.substr(0, 7);
        if (recordMonth != currentMonth)
        {
            continue;
        }

        if (type == "收入")
        {
            totalIncome += std::stoi(amount);
        }
        
        else if (type == "支出")
        {
            totalExpense += std::stoi(amount);
        }
    }
    int balance = totalIncome - totalExpense;

    std::cout << "=====" << currentMonth << "收支统计 =====" << std::endl;
    std::cout << "总收入: " << totalIncome << "元" << std::endl;
    std::cout << "总支出: " << totalExpense << "元" << std::endl;
    std::cout << "结余: " << balance << "元" << std::endl;

    file.close();
}

void editRecord(int targetLine, const std::string& newNote, int newAmount)
{
    std::ifstream fileRead("data.ledger", std::ios::in);
    if (!fileRead.is_open())
    {
        std::cout << "原文件打开失败！" << std::endl;
        return;
    }

    std::ofstream fileWrite("temp.ledger", std::ios::out);
    if (!fileWrite.is_open())
    {
        std::cout << "临时文件打开失败！" << std::endl;
        return;
    }

    int count = 1;
    std::string line;
    bool found = false;

    while(std::getline(fileRead, line))
    {
        if (count == targetLine)
        {
            std::stringstream ss(line);
            std::string date, type, amount, note;

            std::getline(ss, date, '|');
            std::getline(ss, type, '|');
            std::getline(ss, amount, '|');
            std::getline(ss, note, '|');

            fileWrite << date << '|' << type << '|' << newAmount << '|' << newNote << '\n';

            found = true;
            count++;

            continue;
        }

        count++;

        fileWrite << line << '\n';
    }

    fileRead.close();
    fileWrite.close();

    if (found)
    {
        std::remove("data.ledger");
        std::rename("temp.ledger", "data.ledger");
        std::cout << "修改成功！" << std::endl;
    }
    else
    {
        std::remove("temp.ledger");
        std::cout << "行号不存在！" << std::endl;
    }
}

//主函数
int main(int argc, char* argv[])
{
    std::string cmd = argv[1];
    
    if (cmd == "add")
    {
        if (argc < 4 || argc > 5)
        {
            std::cout << "用法：./ledger add <备注> <金额> [--income]" << std::endl;
            return 0;
        }

        std::string note = argv[2];
        int amount = std::stoi(argv[3]);
        if (amount < 0)
        {
            std::cout << "金额不能为负！" << std::endl;
            return 0;
        }

        std::string type = "支出";
        if (argc == 5 && std::string(argv[4]) == "--income")
        {
            type = "收入";
        }

        addRecord(note, amount, type);
    }

    else if (cmd == "list")
    {
        listRecords();
    }

    else if (cmd == "delete")
    {
        if (argc != 3)
        {
            std::cout << "用法：./ledger delete <要删除的行号>" << std::endl;
            return 0;
        }

        int targetLine = std::stoi(argv[2]);
        deleteRecord(targetLine);
    }

    else if (cmd == "summary")
    {
        showSummary();
    }

    else if (cmd == "edit")
    {
        if (argc != 5)
        {
            std::cout << "用法：./ledger edit <要修改的行号> <修改后的备注> <修改后的金额>" << std::endl;

            return 0;
        }
        
        int targetLine = std::stoi(argv[2]);
        std::string newNote = argv[3];
        int newAmount = std::stoi(argv[4]);

        if (newAmount < 0)
        {
            std::cout << "金额不能为负！" << std::endl;
            return 0;
        }

        editRecord(targetLine, newNote, newAmount);
    }

    return 0;
}