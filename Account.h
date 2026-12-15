#ifndef ACCOUNT_H
#define ACCOUNT_H

#include<string>
#include<iostream>
#include<vector>
using namespace std;
struct FixedDepositLot {
    long long id;
    long long start_day;
    long long maturity_day;
    double principal;
    double annual_rate;
    double accrued_interest;
};
struct CreditDebtLot {
    long long id;
    long long created_day;
    long long due_day;
    long long interest_start_day;
    string kind;
    double principal;
    double pending_interest;
};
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
        bool frozen;
        vector<FixedDepositLot> fixed_deposits;
        vector<CreditDebtLot> credit_debts;
        long long next_fixed_id;
        long long next_debt_id;
        int free_repayment_day;
        bool detailed_credit;
        account(long long account_num,string account_nam,string account_typ,string account_own,double account_bal) {
            account_number=account_num;
            account_name=account_nam;
            account_type=account_typ;
            account_owner=account_own;
            p_interest=0;
            frozen=false;
            next_fixed_id=1;
            next_debt_id=1;
            free_repayment_day=0;
            detailed_credit=false;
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
        account(const account &other) {
            account_number=other.account_number;
            account_name=other.account_name;
            account_type=other.account_type;
            account_owner=other.account_owner;
            account_deposit=other.account_deposit;
            account_credit=other.account_credit;
            p_interest=other.p_interest;
            frozen=other.frozen;
            fixed_deposits=other.fixed_deposits;
            credit_debts=other.credit_debts;
            next_fixed_id=other.next_fixed_id;
            next_debt_id=other.next_debt_id;
            free_repayment_day=other.free_repayment_day;
            detailed_credit=other.detailed_credit;
        }
        ~account() {
        }
};
extern vector<account> accounts;
extern vector<string> users;
extern string current_user;
extern bool last_op_success;
#endif
