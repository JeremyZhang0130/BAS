#ifndef ACCOUNT_H
#define ACCOUNT_H

#include<string>
#include<iostream>
#include<vector>
using namespace std;
class account {
    private:
    public:
        long long account_number;
        string account_name;
        string account_type;
        string account_owner;
        double account_deposit;
        double account_credit;
        double p_interest;
        account(long long account_num,string account_nam,string account_typ,string account_own,double account_bal) {
            account_number=account_num;
            account_name=account_nam;
            account_type=account_typ;
            account_owner=account_own;
            p_interest=0;
            if(account_typ=="C")
            {
                account_deposit=0;
                account_credit=account_bal;
            }
            else
            {
                account_deposit=account_bal;
                account_credit=0;
            }
        }
        account(const account& other) {
            account_number=other.account_number;
            account_name=other.account_name;
            account_type=other.account_type;
            account_owner=other.account_owner;
            account_deposit=other.account_deposit;
            account_credit=other.account_credit;
            p_interest=other.p_interest;
        }
        ~account() {
        }
};
extern vector<account> accounts;
extern vector<string> users;
extern string current_user;
extern bool last_op_success;
#endif
