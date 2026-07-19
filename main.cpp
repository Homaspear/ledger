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
void listRecord()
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
        listRecord();
    }

    return 0;
}