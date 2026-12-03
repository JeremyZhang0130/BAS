#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include"Cate.h"
#include"Account.h"
#include"TimeInterest.h"
using namespace std;
vector<account> accounts;
vector<string> users;
string current_user;
Date current_date;
int main() {
    set_date(&current_date,1,1,1970);
    users.push_back("default");
    users.push_back("admin");
    current_user="default";
    cout<<fixed<<setprecision(2);
    string line;
    while(getline(cin,line))
    {
        //去掉行尾的回车符 \r（Windows 文件换行是 \r\n）
        while(!line.empty()&&(line.back()=='\r'||line.back()=='\n'))
            line.pop_back();
        //空行或只含空格的行直接跳过，不输出任何东西
        bool all_space=true;
        for(char c:line)
        {
            if(!isspace((unsigned char)c))
            {
                all_space=false;
                break;
            }
        }
        if(all_space)
            continue;
        istringstream iss(line);
        string action;
        iss>>action;
        act(action, iss, true, line);
    }
    return 0;
}
