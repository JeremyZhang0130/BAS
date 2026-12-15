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
void act(string action, istringstream &iss, bool write_log, string full_line);
int callid=0;
bool silent_mode=false;
bool last_op_success=false;
vector<string> action_log;
//浮点数误差容忍值：判断余额是否为 0 时用的容差（比最小输出精度 0.01 小很多）
const double EPS_ZERO=1e-9;
inline bool is_zero(double x){return fabs(x)<EPS_ZERO;}
void open(istringstream &iss)
{
    long long account_number;
    string account_type,account_name;
    double account_balance;
    iss>> account_number >> account_type >> account_name >> account_balance;
    if(iss.fail()||account_number<=0||account_balance<0||(account_type!="S"&&account_type!="C"))
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(!silent_mode){cout<<"0"<<endl;}
            last_op_success=false;
            return;
        }
    }
    account acc(account_number,account_name,account_type,current_user,account_balance);
    accounts.push_back(acc);
    sort(accounts.begin(),accounts.end(),[](const account &a,const account &b) {
        return a.account_number<b.account_number;
    });
    if(!silent_mode){cout<<"1"<<endl;}
    last_op_success=true;
}
void close(istringstream &iss)
{
    long long account_number;
    iss>> account_number;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner==current_user&&!accounts[i].frozen&&is_zero(accounts[i].account_deposit)&&accounts[i].fixed_deposits.empty()&&accounts[i].credit_debts.empty()&&(accounts[i].account_type!="C"||!accounts[i].detailed_credit||is_zero(accounts[i].p_interest)))
            {
                accounts.erase(accounts.begin()+i);
                if(!silent_mode){cout<<"1"<<endl;}
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void modifyname(istringstream &iss)
{
    long long account_number;
    string account_name;
    iss>> account_number >> account_name;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner==current_user)
            {
                accounts[i].account_name=account_name;
                if(!silent_mode){cout<<"1"<<endl;}
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void modifycredit(istringstream &iss)
{
    long long account_number;
    double account_credit;
    iss>> account_number >> account_credit;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner==current_user&&accounts[i].account_type=="C"&&account_credit>=0)
            {
                accounts[i].account_credit=account_credit;
                if(!silent_mode){cout<<"1"<<endl;}
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void freeze(istringstream &iss)
{
    long long account_number;
    iss>> account_number;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if((current_user=="admin"||accounts[i].account_owner==current_user)&&!accounts[i].frozen)
            {
                accounts[i].frozen=true;
                if(!silent_mode){cout<<"1"<<endl;}
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void unfreeze(istringstream &iss)
{
    long long account_number;
    iss>> account_number;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if((current_user=="admin"||accounts[i].account_owner==current_user)&&accounts[i].frozen)
            {
                accounts[i].frozen=false;
                if(!silent_mode){cout<<"1"<<endl;}
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void account_status(istringstream &iss)
{
    long long account_number;
    iss>> account_number;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(current_user=="admin"||accounts[i].account_owner==current_user)
            {
                if(!silent_mode)
                {
                    if(accounts[i].frozen)
                        cout<<account_number<<" FROZEN"<<endl;
                    else
                        cout<<account_number<<" ACTIVE"<<endl;
                }
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void query(istringstream &iss)
{
    long long account_number;
    iss>> account_number;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner!=current_user)
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            else if(accounts[i].account_type=="S")
            {
                if(!silent_mode){cout<<accounts[i].account_number<<" "<<"S"<<" "<<accounts[i].account_name<<" "<<accounts[i].account_deposit<<endl;}
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<accounts[i].account_number<<" "<<"C"<<" "<<accounts[i].account_name<<" "<<accounts[i].account_deposit<<" "<<accounts[i].account_credit<<endl;}
                last_op_success=true;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void queryall()
{
    int cnt=0;
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_owner!=current_user)
            continue;
        if(accounts[i].account_type=="S")
        {
            if(!silent_mode){cout<<accounts[i].account_number<<" "<<"S"<<" "<<accounts[i].account_name<<" "<<accounts[i].account_deposit<<endl;}
        }
        else if(accounts[i].account_type=="C")
        {
            if(!silent_mode){cout<<accounts[i].account_number<<" "<<"C"<<" "<<accounts[i].account_name<<" "<<accounts[i].account_deposit<<" "<<accounts[i].account_credit<<endl;}
        }
        cnt++;
    }
    if(cnt==0)
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
    }
    else
    {
        last_op_success=true;
    }
}
long long current_day_serial()
{
    return days_from_civil(current_date.year,current_date.month,current_date.day);
}
long long consumption_due_serial(const account &acc)
{
    long long year=current_date.year;
    long long month=current_date.month+1;
    if(month==13)
    {
        month=1;
        year++;
    }
    long long day=acc.free_repayment_day;
    if(day>days_in_month(month,year))
        day=days_in_month(month,year);
    return days_from_civil(year,month,day);
}
void repay_credit(account &acc,double amount)
{
    if(acc.account_type!="C"||!acc.detailed_credit)
    {
        acc.account_deposit+=amount;
        return;
    }
    double debt_to_repay=0;
    if(acc.account_deposit<0)
        debt_to_repay=min(amount,-acc.account_deposit);
    acc.account_deposit+=amount;
    if(is_zero(acc.account_deposit))
        acc.account_deposit=0;
    vector<CreditDebtLot*> order;
    for(size_t i=0;i<acc.credit_debts.size();i++)
        order.push_back(&acc.credit_debts[i]);
    sort(order.begin(),order.end(),[](const CreditDebtLot *a,const CreditDebtLot *b) {
        if(a->interest_start_day!=b->interest_start_day)
            return a->interest_start_day<b->interest_start_day;
        if(a->created_day!=b->created_day)
            return a->created_day<b->created_day;
        return a->id<b->id;
    });
    for(size_t i=0;i<order.size()&&debt_to_repay>EPS_ZERO;i++)
    {
        double paid=min(debt_to_repay,order[i]->principal);
        order[i]->principal-=paid;
        debt_to_repay-=paid;
        if(is_zero(order[i]->principal))
            order[i]->principal=0;
    }
    for(size_t i=0;i<acc.credit_debts.size();)
    {
        if(acc.credit_debts[i].principal<=EPS_ZERO)
            acc.credit_debts.erase(acc.credit_debts.begin()+i);
        else
            i++;
    }
}
void spend_credit(account &acc,double amount,const string &kind)
{
    double old_balance=acc.account_deposit;
    acc.account_deposit-=amount;
    if(is_zero(acc.account_deposit))
        acc.account_deposit=0;
    if(!acc.detailed_credit)
        return;
    double borrowed=amount-(old_balance>0?old_balance:0);
    if(borrowed<=EPS_ZERO)
        return;
    CreditDebtLot debt;
    debt.id=acc.next_debt_id++;
    debt.created_day=current_day_serial();
    debt.due_day=debt.created_day;
    debt.interest_start_day=debt.created_day+1;
    debt.kind=kind;
    debt.principal=borrowed;
    debt.pending_interest=0;
    if(kind=="CONSUMPTION")
    {
        debt.due_day=consumption_due_serial(acc);
        debt.interest_start_day=debt.due_day+1;
    }
    acc.credit_debts.push_back(debt);
}
void set_free_repayment_day(istringstream &iss)
{
    long long account_number;
    int day;
    iss>>account_number>>day;
    if(iss.fail()||day<1||day>31)
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        account &acc=accounts[i];
        if(acc.account_number==account_number)
        {
            if(acc.account_owner!=current_user||acc.account_type!="C"||acc.frozen)
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
                return;
            }
            acc.free_repayment_day=day;
            if(!acc.detailed_credit)
            {
                acc.detailed_credit=true;
                if(acc.account_deposit<0)
                {
                    CreditDebtLot debt;
                    debt.id=acc.next_debt_id++;
                    debt.created_day=current_day_serial();
                    debt.due_day=debt.created_day;
                    debt.interest_start_day=debt.created_day;
                    debt.kind="CASH";
                    debt.principal=-acc.account_deposit;
                    debt.pending_interest=0;
                    acc.credit_debts.push_back(debt);
                }
            }
            if(!silent_mode){cout<<"1"<<endl;}
            last_op_success=true;
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void consume(istringstream &iss)
{
    long long account_number;
    double amount;
    iss>>account_number>>amount;
    if(iss.fail()||amount<0)
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        account &acc=accounts[i];
        if(acc.account_number==account_number)
        {
            if(acc.account_owner!=current_user||acc.account_type!="C"||acc.frozen||!acc.detailed_credit||acc.account_deposit+acc.account_credit+EPS_ZERO<amount)
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
                return;
            }
            spend_credit(acc,amount,"CONSUMPTION");
            if(!silent_mode){cout<<"1"<<endl;}
            last_op_success=true;
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
long long fixed_maturity_serial(long long months)
{
    long long total=current_date.year*12+(current_date.month-1)+months;
    long long year=total/12;
    long long month=total%12+1;
    long long day=current_date.day;
    if(day>days_in_month(month,year))
        day=days_in_month(month,year);
    return days_from_civil(year,month,day);
}
double early_withdrawal_interest(double principal,long long start,long long finish)
{
    double interest=0;
    while(start<finish)
    {
        long long year,month,day;
        civil_from_days(start,&year,&month,&day);
        long long next_year=days_from_civil(year+1,1,1);
        long long days=min(finish-start,next_year-start);
        interest+=principal*SAR/100/days_in_year(year)*days;
        start+=days;
    }
    return interest;
}
void fixed_deposit(istringstream &iss)
{
    long long account_number,months;
    double amount,annual_rate;
    iss>>account_number>>amount>>months>>annual_rate;
    if(iss.fail()||amount<=0||months<=0||months>120000||annual_rate<0)
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        account &acc=accounts[i];
        if(acc.account_number==account_number)
        {
            if(acc.account_owner!=current_user||acc.account_type!="S"||acc.frozen||acc.account_deposit+EPS_ZERO<amount)
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
                return;
            }
            acc.account_deposit-=amount;
            if(is_zero(acc.account_deposit))
                acc.account_deposit=0;
            FixedDepositLot lot;
            lot.id=acc.next_fixed_id++;
            lot.start_day=current_day_serial();
            lot.maturity_day=fixed_maturity_serial(months);
            lot.principal=amount;
            lot.annual_rate=annual_rate;
            lot.accrued_interest=0;
            acc.fixed_deposits.push_back(lot);
            if(!silent_mode){cout<<lot.id<<endl;}
            last_op_success=true;
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void fixed_withdraw(istringstream &iss)
{
    long long account_number,fixed_id;
    double amount;
    iss>>account_number>>fixed_id>>amount;
    if(iss.fail()||amount<=0)
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        account &acc=accounts[i];
        if(acc.account_number!=account_number)
            continue;
        if(acc.account_owner!=current_user||acc.account_type!="S"||acc.frozen)
        {
            if(!silent_mode){cout<<"0"<<endl;}
            last_op_success=false;
            return;
        }
        for(size_t j=0;j<acc.fixed_deposits.size();j++)
        {
            FixedDepositLot &lot=acc.fixed_deposits[j];
            if(lot.id!=fixed_id)
                continue;
            if(amount>lot.principal+EPS_ZERO)
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
                return;
            }
            if(amount>lot.principal)
                amount=lot.principal;
            double old_principal=lot.principal;
            double interest=early_withdrawal_interest(amount,lot.start_day,current_day_serial());
            acc.account_deposit+=amount+interest;
            lot.principal-=amount;
            lot.accrued_interest*=lot.principal/old_principal;
            if(is_zero(lot.principal))
                acc.fixed_deposits.erase(acc.fixed_deposits.begin()+j);
            if(!silent_mode){cout<<"1"<<endl;}
            last_op_success=true;
            return;
        }
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
string serial_date_string(long long serial)
{
    long long year,month,day;
    civil_from_days(serial,&year,&month,&day);
    return to_string(year)+"-"+to_string(month)+"-"+to_string(day);
}
void query_fixed(istringstream &iss)
{
    long long account_number;
    iss>>account_number;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        account &acc=accounts[i];
        if(acc.account_number!=account_number)
            continue;
        if(acc.account_owner!=current_user||acc.account_type!="S"||acc.fixed_deposits.empty())
        {
            if(!silent_mode){cout<<"0"<<endl;}
            last_op_success=false;
            return;
        }
        if(!silent_mode)
        {
            for(size_t j=0;j<acc.fixed_deposits.size();j++)
            {
                FixedDepositLot &lot=acc.fixed_deposits[j];
                cout<<acc.account_number<<" FIXED "<<lot.id<<" "<<lot.principal
                    <<" START "<<serial_date_string(lot.start_day)
                    <<" MATURITY "<<serial_date_string(lot.maturity_day)
                    <<" RATE "<<lot.annual_rate<<" INTEREST "<<lot.accrued_interest<<endl;
            }
        }
        last_op_success=true;
        return;
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void query_credit(istringstream &iss)
{
    long long account_number;
    iss>>account_number;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        account &acc=accounts[i];
        if(acc.account_number!=account_number)
            continue;
        if(acc.account_owner!=current_user||acc.account_type!="C"||!acc.detailed_credit)
        {
            if(!silent_mode){cout<<"0"<<endl;}
            last_op_success=false;
            return;
        }
        if(!silent_mode)
        {
            cout<<acc.account_number<<" FREE_DDL "<<acc.free_repayment_day
                <<" BALANCE "<<acc.account_deposit<<" PENDING_INTEREST "<<acc.p_interest<<endl;
            for(size_t j=0;j<acc.credit_debts.size();j++)
            {
                CreditDebtLot &debt=acc.credit_debts[j];
                cout<<"DEBT "<<debt.id<<" "<<debt.kind<<" "<<debt.principal
                    <<" CREATED "<<serial_date_string(debt.created_day)
                    <<" DUE "<<serial_date_string(debt.due_day)
                    <<" INTEREST_FROM "<<serial_date_string(debt.interest_start_day)
                    <<" PENDING "<<debt.pending_interest<<endl;
            }
        }
        last_op_success=true;
        return;
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void deposit(istringstream &iss)
{
    long long account_number;
    double amount;
    iss>> account_number >> amount;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner==current_user&&!accounts[i].frozen&&amount>=0)
            {
                if(accounts[i].account_type=="C")
                    repay_credit(accounts[i],amount);
                else
                    accounts[i].account_deposit+=amount;
                if(!silent_mode){cout<<"1"<<endl;}
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void withdraw(istringstream &iss)
{
    long long account_number;
    double amount;
    iss>> account_number >> amount;
    if(iss.fail())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==account_number)
        {
            if(accounts[i].account_owner!=current_user||accounts[i].frozen||amount<0)
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            else if(accounts[i].account_type=="S"&&accounts[i].account_deposit+EPS_ZERO>=amount)
            {
                accounts[i].account_deposit-=amount;
                if(is_zero(accounts[i].account_deposit))
                    accounts[i].account_deposit=0;
                if(!silent_mode){cout<<"1"<<endl;}
                last_op_success=true;
            }
            else if(accounts[i].account_type=="C"&&accounts[i].account_deposit+accounts[i].account_credit+EPS_ZERO>=amount)
            {
                spend_credit(accounts[i],amount,"CASH");
                if(!silent_mode){cout<<"1"<<endl;}
                last_op_success=true;
            }
            else
            {
                if(!silent_mode){cout<<"0"<<endl;}
                last_op_success=false;
            }
            return;
        }
    }
    if(!silent_mode){cout<<"0"<<endl;}
    last_op_success=false;
}
void transfer(long long id1,long long id2,double amount)
{
    int i1=-1,i2=-1;
    for(size_t i=0;i<accounts.size();i++)
    {
        if(accounts[i].account_number==id1)
            i1=i;
        if(accounts[i].account_number==id2)
            i2=i;
    }
    if(i1==-1||i2==-1||id1==id2||amount<0||accounts[i1].account_owner!=current_user||accounts[i1].frozen||accounts[i2].frozen)
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    if(accounts[i1].account_type=="S"&&accounts[i1].account_deposit+EPS_ZERO>=amount)
    {
        accounts[i1].account_deposit-=amount;
        if(is_zero(accounts[i1].account_deposit))
            accounts[i1].account_deposit=0;
        if(accounts[i2].account_type=="C")
            repay_credit(accounts[i2],amount);
        else
            accounts[i2].account_deposit+=amount;
        if(!silent_mode){cout<<"1"<<endl;}
        last_op_success=true;
    }
    else if(accounts[i1].account_type=="C"&&accounts[i1].account_deposit+accounts[i1].account_credit+EPS_ZERO>=amount)
    {
        spend_credit(accounts[i1],amount,"CASH");
        if(accounts[i2].account_type=="C")
            repay_credit(accounts[i2],amount);
        else
            accounts[i2].account_deposit+=amount;
        if(!silent_mode){cout<<"1"<<endl;}
        last_op_success=true;
    }
    else
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
    }
}
void log()
{
    if(action_log.empty())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<action_log.size();i++)
    {
        if(!silent_mode){cout<<(i+1)<<" "<<action_log[i]<<endl;}
    }
    last_op_success=true;
}
void rollback(istringstream &iss)
{
    long long rollback_id;
    iss>> rollback_id;
    if(iss.fail()||rollback_id<0)
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    if(rollback_id>callid)
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    else if(rollback_id==callid)
    {
        if(!silent_mode){cout<<"1"<<endl;}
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
        for(size_t i=0;i<static_cast<size_t>(rollback_id)&&i<action_log.size();i++)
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
        if(!silent_mode){cout<<"1"<<endl;}
        last_op_success=true;
    }
}
void save(istringstream &iss)
{
    string filename;
    iss>> filename;
    ofstream outfile(filename);
    if(!outfile.is_open())
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    for(size_t i=0;i<action_log.size();i++)
    {
        outfile<<(i+1)<<" "<<action_log[i]<<endl;
    }
    outfile.close();
    if(!silent_mode){cout<<"1"<<endl;}
    last_op_success=true;
}
void resume(istringstream &iss)
{
    string filename;
    iss>> filename;
    if(callid>0)
    {
        if(!silent_mode){cout<<"0"<<endl;}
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
        if(!silent_mode){cout<<"0"<<endl;}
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
        size_t noname=0;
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
        if(!silent_mode){cout<<"0"<<endl;}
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
    for(size_t i=0;i<replay_lines.size();i++)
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
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    if(!silent_mode){cout<<"1"<<endl;}
    last_op_success=true;
}
#endif
