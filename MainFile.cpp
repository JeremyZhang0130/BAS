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
        if(line.empty())
            continue;
        istringstream iss(line);
        string action;
        iss>>action;
        act(action, iss, true, line);
    }
    return 0;
}
