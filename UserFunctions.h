#ifndef USERFUNCTIONS_H
#define USERFUNCTIONS_H//ai debug时教我的，防止重复定义

#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include<fstream>
#include<sstream>
#include "Account.h"
using namespace std;
bool user_exists(string user_name)
{
    for(const string &user:users)
    {
        if(user==user_name)
            return true;
    }
    return false;
}
void create_user(istringstream &iss)
{
    string user_name;
    iss>> user_name;
    if(current_user!="admin"||user_exists(user_name))
    {
        if(!silent_mode)
        {
            cout<<"0"<<endl;
        }
        last_op_success=false;
        return;
    }
    for(char c:user_name)
    {
        if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')))
        {
            if(!silent_mode)
            {
                cout<<"0"<<endl;
            }
            last_op_success=false;
            return;
        }
    }
    users.push_back(user_name);
    if(!silent_mode)
    {
        cout<<"1"<<endl;
    }
    last_op_success=true;
}
void delete_user(istringstream &iss)
{
    string user_name;
    iss>> user_name;
    if(current_user!="admin"||!user_exists(user_name)||user_name=="admin")
    {
        if(!silent_mode)
        {
            cout<<"0"<<endl;
        }
        last_op_success=false;
        return;
    }
    for(const account &acc:accounts)
    {
        if(acc.account_owner==user_name)
        {
            if(!silent_mode)
            {
                cout<<"0"<<endl;
            }
            last_op_success=false;
            return;
        }
    }
    for(size_t i=0;i<users.size();i++)
    {
        if(users[i]==user_name)
        {
            users.erase(users.begin()+i);
            break;
        }
    }
    if(!silent_mode)
    {
        cout<<"1"<<endl;
    }
    last_op_success=true;
}
void query_user(istringstream &iss)
{
    string user_name;
    iss>> user_name;
    if(current_user!="admin"||!user_exists(user_name))
    {
        if(!silent_mode)
        {
            cout<<"0"<<endl;
        }
        last_op_success=false;
        return;
    }
    int cnt=0;
    for(const account &acc:accounts)
    {
        if(acc.account_owner!=user_name)
            continue;
        if(acc.account_type=="S")
        {
            if(!silent_mode)
            {
                cout<<acc.account_number<<" "<<"S"<<" "<<acc.account_name<<" "<<acc.account_deposit<<endl;
            }
        }
        else if(acc.account_type=="C")
        {
            if(!silent_mode)
            {
                cout<<acc.account_number<<" "<<"C"<<" "<<acc.account_name<<" "<<acc.account_deposit<<" "<<acc.account_credit<<endl;
            }
        }
        cnt++;
    }
    if(cnt==0)
    {
        if(!silent_mode)
        {
            cout<<"0"<<endl;
        }
        last_op_success=false;
    }
    else
    {
        last_op_success=true;
    }
}
void query_userlist()
{
    if(current_user!="admin"||users.size()==0)
    {
        if(!silent_mode)
        {
            cout<<"0"<<endl;
        }
        last_op_success=false;
        return;
    }
    vector<string> sorted_users=users;
    sort(sorted_users.begin(),sorted_users.end());
    for(const string &user:sorted_users)
    {
        int cnt=0;
        for(const account &acc:accounts)
        {
            if(acc.account_owner==user)
                cnt++;
        }
        if(!silent_mode)
        {
            cout<<"USER "<<user<<" "<<cnt<<endl;
        }
    }
    last_op_success=true;
}
void switch_user(istringstream &iss)
{
    string user_name;
    iss>> user_name;
    if(!user_exists(user_name))
    {
        if(!silent_mode)
        {
            cout<<"0"<<endl;
        }
        last_op_success=false;
        return;
    }
    current_user=user_name;
    if(!silent_mode)
    {
        cout<<"1"<<endl;
    }
    last_op_success=true;
}
void whoami()
{
    if(!silent_mode)
    {
        cout<<current_user<<endl;
    }
    last_op_success=true;
}
#endif
