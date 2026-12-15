#ifndef CATE_H
#define CATE_H

#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
#include<vector>
#include"BasicFunctions.h"
#include"UserFunctions.h"
#include"Account.h"
#include"TimeInterest.h"
using namespace std;
vector<string> read_all_tokens(istringstream &iss)
{
    vector<string> tokens;
    string tmp;
    while(iss>>tmp)
        tokens.push_back(tmp);
    return tokens;
}
bool is_int_token(const string &s)
{
    if(s.empty())
        return false;
    size_t start=0;
    if(s[0]=='-')
    {
        if(s.size()==1)
            return false;
        start=1;
    }
    for(size_t i=start;i<s.size();i++)
    {
        if(s[i]<'0'||s[i]>'9')
            return false;
    }
    return true;
}
bool is_double_token(const string &s)
{
    if(s.empty())
        return false;
    size_t start = 0;
    if(s[0] == '-')
    {
        if(s.size() == 1)
            return false;
        start = 1;
    }
    bool has_dot = false;
    bool has_digit = false;
    for(size_t i = start; i < s.size(); i++)
    {
        if(s[i] == '.')
        {
            if(has_dot)
                return false;
            has_dot = true;
        }
        else if(s[i] >= '0' &&s[i] <= '9')
        {
            has_digit = true;
        }
        else
            return false;
    }
    return has_digit;
}
bool is_uint_token(const string &s)
{
    if(s.empty())
        return false;
    for(char c:s)
    {
        if(c<'0'||c>'9')
            return false;
    }
    return true;
}
istringstream make_stream(const vector<string> &tokens)
{
    string joined;
    for(size_t i=0;i<tokens.size();i++)
    {
        if(i>0)
            joined+=" ";
        joined+=tokens[i];
    }
    return istringstream(joined);
}
void act(string action, istringstream &iss, bool write_log, string full_line)
{
    vector<string> tokens=read_all_tokens(iss);
    int n=tokens.size();
    bool should_log = (action=="OPEN"||action=="CLOSE"||action=="MODIFY"||
                       action=="DEPOSIT"||action=="WITHDRAW"||action=="TRANSFER"||
                       action=="FIXED_DEPOSIT"||action=="FIXED_WITHDRAW"||action=="CONSUME"||action=="SET"||
                       action=="FREEZE"||action=="UNFREEZE"||
                       action=="ADD_DAY"||action=="SET_DATE"||
                       action=="CREATE_USER"||action=="DELETE_USER"||action=="SWITCH");
    bool ok=true;
    if(action=="OPEN")
    {
        if(n!=4||!is_int_token(tokens[0])||!is_double_token(tokens[3]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            open(s2);
        }
    }
    else if(action=="CLOSE")
    {
        if(n!=1||!is_int_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            close(s2);
        }
    }
    else if(action=="MODIFY")
    {
        if(n!=3||(tokens[0]!="NAME"&&tokens[0]!="CREDIT"))
        {
            ok=false;
        }
        else if(tokens[0]=="NAME")
        {
            if(!is_int_token(tokens[1]))
                ok=false;
            else
            {
                istringstream s2=make_stream(vector<string>(tokens.begin()+1,tokens.end()));
                modifyname(s2);
            }
        }
        else
        {
            if(!is_int_token(tokens[1])||!is_double_token(tokens[2]))
                ok=false;
            else
            {
                istringstream s2=make_stream(vector<string>(tokens.begin()+1,tokens.end()));
                modifycredit(s2);
            }
        }
    }
    else if(action=="SET")
    {
        if(n!=3||tokens[0]!="FREEDDL"||!is_int_token(tokens[1])||!is_uint_token(tokens[2]))
            ok=false;
        else
        {
            istringstream s2=make_stream(vector<string>(tokens.begin()+1,tokens.end()));
            set_free_repayment_day(s2);
        }
    }
    else if(action=="QUERY_FIXED")
    {
        if(n!=1||!is_int_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            query_fixed(s2);
        }
    }
    else if(action=="QUERY_CREDIT")
    {
        if(n!=1||!is_int_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            query_credit(s2);
        }
    }
    else if(action=="QUERY")
    {
        if(n!=1||!is_int_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            query(s2);
        }
    }
    else if(action=="QUERYALL")
    {
        if(n!=0)
            ok=false;
        else
            queryall();
    }
    else if(action=="FIXED_DEPOSIT")
    {
        if(n!=4||!is_int_token(tokens[0])||!is_double_token(tokens[1])||!is_int_token(tokens[2])||!is_double_token(tokens[3]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            fixed_deposit(s2);
        }
    }
    else if(action=="FIXED_WITHDRAW")
    {
        if(n!=3||!is_int_token(tokens[0])||!is_int_token(tokens[1])||!is_double_token(tokens[2]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            fixed_withdraw(s2);
        }
    }
    else if(action=="CONSUME")
    {
        if(n!=2||!is_int_token(tokens[0])||!is_double_token(tokens[1]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            consume(s2);
        }
    }
    else if(action=="DEPOSIT")
    {
        if(n!=2||!is_int_token(tokens[0])||!is_double_token(tokens[1]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            deposit(s2);
        }
    }
    else if(action=="WITHDRAW")
    {
        if(n!=2||!is_int_token(tokens[0])||!is_double_token(tokens[1]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            withdraw(s2);
        }
    }
    else if(action=="TRANSFER")
    {
        if(n!=3||!is_int_token(tokens[0])||!is_int_token(tokens[1])||!is_double_token(tokens[2]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            long long id1,id2;
            double amount;
            if(!(s2 >> id1 >> id2 >> amount))
                ok = false;
            else
                transfer(id1,id2,amount);
        }
    }
    else if(action=="FREEZE")
    {
        if(n!=1||!is_int_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            freeze(s2);
        }
    }
    else if(action=="UNFREEZE")
    {
        if(n!=1||!is_int_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            unfreeze(s2);
        }
    }
    else if(action=="STATUS")
    {
        if(n!=1||!is_int_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            account_status(s2);
        }
    }
    else if(action=="SHOW_DATE")
    {
        if(n!=0)
            ok=false;
        else
            show_date(&current_date);
    }
    else if(action=="ADD_DAY")
    {
        if(n!=1||!is_uint_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            add_day_command(s2);
        }
    }
    else if(action=="SET_DATE")
    {
        if(n!=3||!is_uint_token(tokens[0])||!is_uint_token(tokens[1])||!is_uint_token(tokens[2]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            set_date_command(s2);
        }
    }
    else if(action=="CREATE_USER")
    {
        if(n!=1)
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            create_user(s2);
        }
    }
    else if(action=="DELETE_USER")
    {
        if(n!=1)
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            delete_user(s2);
        }
    }
    else if(action=="QUERY_USER")
    {
        if(n!=1)
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            query_user(s2);
        }
    }
    else if(action=="QUERY_USERLIST")
    {
        if(n!=0)
            ok=false;
        else
            query_userlist();
    }
    else if(action=="SWITCH")
    {
        if(n!=1)
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            switch_user(s2);
        }
    }
    else if(action=="WHOAMI")
    {
        if(n!=0)
            ok=false;
        else
            whoami();
    }
    else if(action=="LOG")
    {
        if(n!=0)
            ok=false;
        else
            log();
    }
    else if(action=="ROLLBACK")
    {
        if(n!=1||!is_uint_token(tokens[0]))
            ok=false;
        else
        {
            istringstream s2=make_stream(tokens);
            rollback(s2);
        }
    }
    else if(action=="SAVE")
    {
        if(n!=1)
        {
            ok=false;
        }
        else
        {
            istringstream s2=make_stream(tokens);
            save(s2);
        }
        if(!ok)
        {
            last_op_success=false;
            if(!silent_mode)
                cout<<"0"<<endl;
            return;
        }
        return;
    }
    else if(action=="RESUME")
    {
        if(n!=1)
        {
            ok=false;
        }
        else
        {
            istringstream s2=make_stream(tokens);
            resume(s2);
        }
        if(!ok)
        {
            last_op_success=false;
            if(!silent_mode)
                cout<<"0"<<endl;
            return;
        }
        return;
    }
    else
    {
        ok=false;
    }
    if(!ok)
    {
        last_op_success=false;
        if(!silent_mode)
            cout<<"0"<<endl;
        return;
    }
    if(write_log&&should_log&&last_op_success)
    {
        callid++;
        action_log.push_back(full_line);
    }
}
#endif
