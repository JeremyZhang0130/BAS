#ifndef USERFUNCTIONS_H
#define USERFUNCTIONS_H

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
    for(int i=0;i<users.size();i++)
    {
        if(users[i]==user_name)
            return true;
    }
    return false;
}
void create_user(istringstream& iss)
{
    string user_name;
    iss>> user_name;
    if(current_user!="admin"||user_exists(user_name))
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<user_name.size();i++)
    {
        char c=user_name[i];
        if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')))
        {
            cout<<"0"<<endl;
            last_op_success=false;
            return;
        }
    }
    users.push_back(user_name);
    cout<<"1"<<endl;
    last_op_success=true;
}
void delete_user(istringstream& iss)
{
    string user_name;
    iss>> user_name;
    if(current_user!="admin"||!user_exists(user_name)||user_name=="admin")
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_owner==user_name)
        {
            cout<<"0"<<endl;
            last_op_success=false;
            return;
        }
    }
    for(int i=0;i<users.size();i++)
    {
        if(users[i]==user_name)
        {
            users.erase(users.begin()+i);
            break;
        }
    }
    cout<<"1"<<endl;
    last_op_success=true;
}
void query_user(istringstream& iss)
{
    string user_name;
    iss>> user_name;
    if(current_user!="admin"||!user_exists(user_name))
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    int cnt=0;
    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_owner!=user_name)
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
void query_userlist()
{
    if(current_user!="admin"||users.size()==0)
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    vector<string> sorted_users=users;
    sort(sorted_users.begin(),sorted_users.end());
    for(int i=0;i<sorted_users.size();i++)
    {
        int cnt=0;
        for(int j=0;j<accounts.size();j++)
        {
            if(accounts[j].account_owner==sorted_users[i])
                cnt++;
        }
        cout<<"USER "<<sorted_users[i]<<" "<<cnt<<endl;
    }
    last_op_success=true;
}
void switch_user(istringstream& iss)
{
    string user_name;
    iss>> user_name;
    if(!user_exists(user_name))
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    current_user=user_name;
    cout<<"1"<<endl;
    last_op_success=true;
}
void whoami()
{
    cout<<current_user<<endl;
    last_op_success=true;
}
#endif
