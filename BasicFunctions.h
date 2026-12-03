#ifndef BASICFUNCTIONS_H
#define BASICFUNCTIONS_H

#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<algorithm>
#include<sstream>
#include<cmath>
#include "Account.h"
#include "TimeInterest.h"
using namespace std;
void act(string action, istringstream& iss, bool write_log, string full_line);
int callid=0;
bool silent_mode=false;
bool last_op_success=false;
vector<string> action_log;
//浮点数误差容忍值：判断余额是否为 0 时用的容差（比最小输出精度 0.01 小很多）
const double EPS_ZERO=1e-9;
inline bool is_zero(double x){return fabs(x)<EPS_ZERO;}
void open(istringstream& iss)
{
    long long account_number;
    string account_type,account_name;
    double account_balance;
    iss>> account_number >> account_type >> account_name >> account_balance;
    if(iss.fail()||account_number<=0||account_balance<0||(account_type!="S"&&account_type!="C"))
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            cout<<"0"<<endl;
            last_op_success=false;
            return;
        }
    }
    account acc(account_number,account_name,account_type,current_user,account_balance);
    accounts.push_back(acc);
    sort(accounts.begin(),accounts.end(),[](const account& a,const account& b) {
        return a.account_number<b.account_number;
    });
    cout<<"1"<<endl;
    last_op_success=true;
}
void close(istringstream& iss)
{
    long long account_number;
    iss>> account_number;
    if(iss.fail())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner==current_user&&is_zero(accounts[i].account_deposit))
            {
                accounts.erase(accounts.begin()+i);
                cout<<"1"<<endl;
                last_op_success=true;
            }
            else
            {
                cout<<"0"<<endl;
                last_op_success=false;
            }
            return;
        }
    }
    cout<<"0"<<endl;
    last_op_success=false;
}
void modifyname(istringstream& iss)
{
    long long account_number;
    string account_name;
    iss>> account_number >> account_name;
    if(iss.fail())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner==current_user)
            {
                accounts[i].account_name=account_name;
                cout<<"1"<<endl;
                last_op_success=true;
            }
            else
            {
                cout<<"0"<<endl;
                last_op_success=false;
            }
            return;
        }
    }
    cout<<"0"<<endl;
    last_op_success=false;
}
void modifycredit(istringstream& iss)
{
    long long account_number;
    double account_credit;
    iss>> account_number >> account_credit;
    if(iss.fail())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner==current_user&&accounts[i].account_type=="C"&&account_credit>=0)
            {
                accounts[i].account_credit=account_credit;
                cout<<"1"<<endl;
                last_op_success=true;
            }
            else
            {
                cout<<"0"<<endl;
                last_op_success=false;
            }
            return;
        }
    }
    cout<<"0"<<endl;
    last_op_success=false;
}
void query(istringstream& iss)
{
    long long account_number;
    iss>> account_number;
    if(iss.fail())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner!=current_user)
            {
                cout<<"0"<<endl;
                last_op_success=false;
            }
            else if(accounts[i].account_type=="S")
            {
                cout<<accounts[i].account_number<<" "<<"S"<<" "<<accounts[i].account_name<<" "<<accounts[i].account_deposit<<endl;
                last_op_success=true;
            }
            else
            {
                cout<<accounts[i].account_number<<" "<<"C"<<" "<<accounts[i].account_name<<" "<<accounts[i].account_deposit<<" "<<accounts[i].account_credit<<endl;
                last_op_success=true;
            }
            return;
        }
    }
    cout<<"0"<<endl;
    last_op_success=false;
}
void queryall()
{
    int cnt=0;
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_owner!=current_user)
            continue;
        if(accounts[i].account_type=="S")
            cout<<accounts[i].account_number<<" "<<"S"<<" "<<accounts[i].account_name<<" "<<accounts[i].account_deposit<<endl;
        else if(accounts[i].account_type=="C")
            cout<<accounts[i].account_number<<" "<<"C"<<" "<<accounts[i].account_name<<" "<<accounts[i].account_deposit<<" "<<accounts[i].account_credit<<endl;
        cnt++;
    }
    if(cnt==0)
    {
        cout<<"0"<<endl;
        last_op_success=false;
    }
    else
    {
        last_op_success=true;
    }
}
void deposit(istringstream& iss)
{
    long long account_number;
    double amount;
    iss>> account_number >> amount;
    if(iss.fail())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner==current_user&&amount>=0)
            {
                accounts[i].account_deposit+=amount;
                cout<<"1"<<endl;
                last_op_success=true;
            }
            else
            {
                cout<<"0"<<endl;
                last_op_success=false;
            }
            return;
        }
    }
    cout<<"0"<<endl;
    last_op_success=false;
}
void withdraw(istringstream& iss)
{
    long long account_number;
    double amount;
    iss>> account_number >> amount;
    if(iss.fail())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner!=current_user||amount<0)
            {
                cout<<"0"<<endl;
                last_op_success=false;
            }
            else if(accounts[i].account_type=="S"&&accounts[i].account_deposit+EPS_ZERO>=amount)
            {
                accounts[i].account_deposit-=amount;
                if(is_zero(accounts[i].account_deposit))
                    accounts[i].account_deposit=0;
                cout<<"1"<<endl;
                last_op_success=true;
            }
            else if(accounts[i].account_type=="C"&&accounts[i].account_deposit+accounts[i].account_credit+EPS_ZERO>=amount)
            {
                accounts[i].account_deposit-=amount;
                if(is_zero(accounts[i].account_deposit))
                    accounts[i].account_deposit=0;
                cout<<"1"<<endl;
                last_op_success=true;
            }
            else
            {
                cout<<"0"<<endl;
                last_op_success=false;
            }
            return;
        }
    }
    cout<<"0"<<endl;
    last_op_success=false;
}
void transfer(long long id1,long long id2,double amount)
{
    int i1=-1,i2=-1;
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==id1)
            i1=i;
        if(accounts[i].account_number==id2)
            i2=i;
    }
    if(i1==-1||i2==-1||id1==id2||amount<0||accounts[i1].account_owner!=current_user)
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    if(accounts[i1].account_type=="S"&&accounts[i1].account_deposit+EPS_ZERO>=amount)
    {
        accounts[i1].account_deposit-=amount;
        if(is_zero(accounts[i1].account_deposit))
            accounts[i1].account_deposit=0;
        accounts[i2].account_deposit+=amount;
        cout<<"1"<<endl;
        last_op_success=true;
    }
    else if(accounts[i1].account_type=="C"&&accounts[i1].account_deposit+accounts[i1].account_credit+EPS_ZERO>=amount)
    {
        accounts[i1].account_deposit-=amount;
        if(is_zero(accounts[i1].account_deposit))
            accounts[i1].account_deposit=0;
        accounts[i2].account_deposit+=amount;
        cout<<"1"<<endl;
        last_op_success=true;
    }
    else
    {
        cout<<"0"<<endl;
        last_op_success=false;
    }
}
void log()
{
    if(action_log.empty())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<action_log.size();i++)
    {
        cout<<(i+1)<<" "<<action_log[i]<<endl;
    }
    last_op_success=true;
}
void rollback(istringstream& iss)
{
    long long rollback_id;
    iss>> rollback_id;
    if(iss.fail()||rollback_id<0)
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    if(rollback_id>callid)
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    else if(rollback_id==callid)
    {
        cout<<"1"<<endl;
        last_op_success=true;
        return;
    }
    else
    {
        users.clear();
        accounts.clear();
        set_date(&current_date,1,1,1970);
        users.push_back("default");
        users.push_back("admin");
        current_user="default";
        vector<string> kept_lines;
        silent_mode=true;
        for(int i=0;i<rollback_id&&i<action_log.size();i++)
        {
            string line=action_log[i];
            istringstream iss_line(line);
            string action;
            iss_line>>action;
            act(action, iss_line, false, line);
            kept_lines.push_back(line);
        }
        silent_mode=false;
        action_log=kept_lines;
        callid=rollback_id;
        cout<<"1"<<endl;
        last_op_success=true;
    }
}
void save(istringstream& iss)
{
    string filename;
    iss>> filename;
    ofstream outfile(filename);
    if(!outfile.is_open())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<action_log.size();i++)
    {
        outfile<<(i+1)<<" "<<action_log[i]<<endl;
    }
    outfile.close();
    cout<<"1"<<endl;
    last_op_success=true;
}
void resume(istringstream& iss)
{
    string filename;
    iss>> filename;
    if(callid>0)
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    ifstream infile(filename);
    if(!infile.is_open())
    {
        infile.clear();
        infile.open(filename+".txt");
    }
    if(!infile.is_open())
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    string line;
    vector<string> replay_lines;
    bool format_ok=true;
    while(getline(infile,line))
    {
        //去掉行尾的回车符 \r（Windows 文件换行是 \r\n）
        while(!line.empty()&&(line[line.size()-1]=='\r'||line[line.size()-1]=='\n'))
            line.erase(line.size()-1);
        if(line.empty())
            continue;
        int noname=0;
        while(noname<line.size()&&line[noname]<'A')
        {
            noname++;
        }
        if(noname>=line.size())
        {
            //这一行不是空行却找不到命令字母，说明文件格式不对
            format_ok=false;
            break;
        }
        replay_lines.push_back(line.substr(noname));
    }
    infile.close();
    if(!format_ok)
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    users.clear();
    accounts.clear();
    set_date(&current_date,1,1,1970);
    users.push_back("default");
    users.push_back("admin");
    current_user="default";
    action_log.clear();
    silent_mode=true;
    bool all_ok=true;
    for(int i=0;i<replay_lines.size();i++)
    {
        string rline=replay_lines[i];
        istringstream iss_line(rline);
        string action;
        iss_line>>action;
        last_op_success=true;
        act(action, iss_line, true, rline);
        if(!last_op_success)
        {
            all_ok=false;
            break;
        }
    }
    silent_mode=false;
    if(!all_ok)
    {
        action_log.clear();
        users.clear();
        accounts.clear();
        set_date(&current_date,1,1,1970);
        users.push_back("default");
        users.push_back("admin");
        current_user="default";
        callid=0;
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    cout<<"1"<<endl;
    last_op_success=true;
}
#endif
