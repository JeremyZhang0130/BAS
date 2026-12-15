#ifndef TIMEINTEREST_H_INCLUDED
#define TIMEINTEREST_H_INCLUDED
#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <cmath>
#include "Account.h"
using namespace std;
extern bool silent_mode;
typedef struct{
    long long day;
    long long month;
    long long year;
    int weekday;
}Date;

const double SAR=1.15;    //储蓄账户年利率（%）
const double CAR=2.25;     //信用账户年利率（%）
const double CDR=0.05;      //信用账户透支后每天的利息利率（%）
//每月天数固定表
int calendar[12]={31,28,31,30,31,30,31,31,30,31,30,31};
string weekday[7]={"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
string month_name[12]={"January","February","March","April","May","June","July","August","September","October","November","December"};
extern Date current_date;
long long days_from_civil(long long y,long long m,long long d);
bool isLeapYear(long long year) {
    return (year % 4==0 && year % 100!=0)||(year % 400==0);
}
long long days_in_year(long long year)
{
    if(isLeapYear(year))
    {
        return 366;
    }
    return 365;
}
long long days_in_month(long long month,long long year)
{
    if(month==2&&isLeapYear(year))
    {
        return 29;
    }
    return calendar[month-1];
}
void add_day(Date *date,long long days)
{
    while(days>0)
    {
        long long days_of_month=calendar[date->month-1];
        if (date->month==2&&isLeapYear(date->year))
        {
            days_of_month=29;
        }
        if (date->day+days>days_of_month) {
            days -= (days_of_month-date->day+1);
            date->weekday=(date->weekday+(days_of_month-date->day+1)) % 7;
            date->day=1;
            if (date->month==12) {
                date->month=1;
                date->year++;
            } else {
                date->month++;
            }
        } else {
            date->day+=days;
            date->weekday=(date->weekday+days) % 7;
            days=0;
        }
    }
}
bool is_valid_date(long long day,long long month,long long year)
{
    if (year<=0||month<1||month>12||day<1) {
        return false;
    }
    return day<=days_in_month(month,year);
}
bool is_later_date(long long day,long long month,long long year,Date *date)
{
    if (year!=date->year) {
        return year>date->year;
    }
    if (month!=date->month) {
        return month>date->month;
    }
    return day>date->day;
}
void set_date(Date *date,long long day,long long month,long long year)
{
    date->day=day;
    date->month=month;
    date->year=year;
    long long adjusted_month=month;
    long long adjusted_year=year;
    if (adjusted_month<3) {
        adjusted_month+=12;
        adjusted_year--;
    }
    long long week=(day+(13*adjusted_month+8) / 5+adjusted_year+adjusted_year / 4-adjusted_year / 100+adjusted_year / 400) % 7;    //蔡勒公式：0 代表星期日
    date->weekday=(week+6) % 7;    //换算成 0 代表星期一，方便后面 weekday 数组取值
}
void show_date(Date *date)
{
    if(!silent_mode){cout<<weekday[date->weekday]<<", "<<month_name[date->month-1]<<" "<<date->day<<", "<<date->year<<endl;}
    last_op_success=true;
}
//算一个账户一天产生的利息
double daily_interest_amount(account *acc,Date *date)
{
    double rate;
    if (acc->account_type=="C" &&acc->account_deposit<0)
    {
        rate=CDR / 100;
    }
    else if(acc->account_type=="C")
    {
        rate=CAR / 100 / days_in_year(date->year);
    }
    else
    {
        rate=SAR / 100 / days_in_year(date->year);
    }
    return acc->account_deposit*rate;
}
//每月 1 号把上个月攒的利息加到本金里
void settle_interest()
{
    for (size_t i=0; i<accounts.size(); i++)
    {
        account &acc=accounts[i];
        if(acc.account_type=="C"&&acc.detailed_credit)
        {
            double debt_total=0;
            for(size_t j=0;j<acc.credit_debts.size();j++)
            {
                acc.credit_debts[j].principal-=acc.credit_debts[j].pending_interest;
                acc.credit_debts[j].pending_interest=0;
                debt_total+=acc.credit_debts[j].principal;
            }
            acc.account_deposit+=acc.p_interest;
            acc.p_interest=0;
            double debt_difference=(acc.account_deposit<0?-acc.account_deposit:0)-debt_total;
            if(debt_difference>1e-9)
            {
                CreditDebtLot debt;
                debt.id=acc.next_debt_id++;
                debt.created_day=days_from_civil(current_date.year,current_date.month,current_date.day);
                debt.due_day=debt.created_day;
                debt.interest_start_day=debt.created_day;
                debt.kind="INTEREST";
                debt.principal=debt_difference;
                debt.pending_interest=0;
                acc.credit_debts.push_back(debt);
            }
            else if(debt_difference< -1e-9)
            {
                double excess=-debt_difference;
                for(size_t j=acc.credit_debts.size();j>0&&excess>1e-9;)
                {
                    j--;
                    double offset=min(excess,acc.credit_debts[j].principal);
                    acc.credit_debts[j].principal-=offset;
                    excess-=offset;
                }
                for(size_t j=0;j<acc.credit_debts.size();)
                {
                    if(acc.credit_debts[j].principal<=1e-9)
                        acc.credit_debts.erase(acc.credit_debts.begin()+j);
                    else
                        j++;
                }
            }
        }
        else
        {
            acc.account_deposit+=acc.p_interest;
            acc.p_interest=0;
        }
    }
}
//定期到期时本息自动转回活期，定期内部采用单利计息
void mature_fixed_deposits(Date *date)
{
    long long today=days_from_civil(date->year,date->month,date->day);
    for(size_t i=0;i<accounts.size();i++)
    {
        account &acc=accounts[i];
        for(size_t j=0;j<acc.fixed_deposits.size();)
        {
            if(acc.fixed_deposits[j].maturity_day<=today)
            {
                acc.account_deposit+=acc.fixed_deposits[j].principal+acc.fixed_deposits[j].accrued_interest;
                acc.fixed_deposits.erase(acc.fixed_deposits.begin()+j);
            }
            else
                j++;
        }
    }
}
//每天结束时按当天余额算利息，先记在账上不加到本金里
void accrue_interest(Date *date)
{
    long long today=days_from_civil(date->year,date->month,date->day);
    for (size_t i=0; i<accounts.size(); i++)
    {
        account &acc=accounts[i];
        if(acc.account_type=="S")
        {
            acc.p_interest+=daily_interest_amount(&acc,date);
            for(size_t j=0;j<acc.fixed_deposits.size();j++)
            {
                FixedDepositLot &lot=acc.fixed_deposits[j];
                lot.accrued_interest+=lot.principal*lot.annual_rate/100/days_in_year(date->year);
            }
        }
        else if(acc.detailed_credit)
        {
            if(acc.account_deposit>0)
                acc.p_interest+=acc.account_deposit*CAR/100/days_in_year(date->year);
            for(size_t j=0;j<acc.credit_debts.size();j++)
            {
                CreditDebtLot &debt=acc.credit_debts[j];
                if(today>=debt.interest_start_day)
                {
                    double interest=-debt.principal*CDR/100;
                    debt.pending_interest+=interest;
                    acc.p_interest+=interest;
                }
            }
        }
        else
            acc.p_interest+=daily_interest_amount(&acc,date);
    }
}
bool has_time_sensitive_state()
{
    for(const account &acc:accounts)
    {
        if(!acc.fixed_deposits.empty()||!acc.credit_debts.empty()||(acc.detailed_credit&&(acc.account_deposit<0||acc.p_interest<0)))
            return true;
    }
    return false;
}
//一次性给所有账户算 days 天的利息（按 y 年 m 月的利率），效果等同一天一天加
void bulk_accrue(long long y,long long,long long days)
{
    for (size_t i=0; i<accounts.size(); i++)
    {
        double rate;
        if (accounts[i].account_type=="C" &&accounts[i].account_deposit<0)
            rate=CDR/100;
        else if (accounts[i].account_type=="C")
            rate=CAR/100.0/days_in_year(y);
        else
            rate=SAR/100.0/days_in_year(y);
        accounts[i].p_interest+=accounts[i].account_deposit*rate*days;
    }
}
//把日期换算成从 1970-1-1 起的天数编号，方便快速计算超大跨度日期
long long days_from_civil(long long y,long long m,long long d)
{
    y-=m<=2;
    long long era_numerator;
    if(y>=0)
        era_numerator=y;
    else
        era_numerator=y-399;
    long long era=era_numerator/400;
    long long yoe=y-era*400;
    long long adjusted_month;
    if(m>2)
        adjusted_month=m-3;
    else
        adjusted_month=m+9;
    long long doy=(153*adjusted_month+2)/5+d-1;
    long long doe=yoe*365+yoe/4-yoe/100+doy;
    return era*146097+doe-719468;
}
void civil_from_days(long long z,long long *y,long long *m,long long *d)
{
    z+=719468;
    long long era_numerator;
    if(z>=0)
        era_numerator=z;
    else
        era_numerator=z-146096;
    long long era=era_numerator/146097;
    long long doe=z-era*146097;
    long long yoe=(doe-doe/1460+doe/36524-doe/146096)/365;
    long long yy=yoe+era*400;
    long long doy=doe-(365*yoe+yoe/4-yoe/100);
    long long mp=(5*doy+2)/153;
    long long dd=doy-(153*mp+2)/5+1;
    long long mm;
    if(mp<10)
        mm=mp+3;
    else
        mm=mp-9;
    *y=yy+(mm<=2);
    *m=mm;
    *d=dd;
}
//从公元 1 年到 y 年一共有多少个闰年
long long g_leaps(long long y)
{
    return y/4-y/100+y/400;
}
//从 y0 年开始连续 n 年里有几个闰年
long long count_leaps(long long y0,long long n)
{
    if (n<=0)
        return 0;
    return g_leaps(y0+n-1)-g_leaps(y0-1);
}
//一个月的利息乘数：1 + 日利率 × 这个月的天数
double month_factor(bool is_c,bool neg,long long y,long long m)
{
    double r;
    if (is_c&&neg)
        r=CDR/100;
    else if (is_c)
        r=CAR/100.0/days_in_year(y);
    else
        r=SAR/100.0/days_in_year(y);
    return 1.0+r*days_in_month(m,y);
}
//整年利息乘数：y 年 1 月 1 日（利息已入账）→ y+1 年 1 月 1 日（利息已入账）
double year_factor(bool is_c,bool neg,long long y)
{
    double f=1.0;
    for (int m=1;m<=12;m++)
        f*=month_factor(is_c,neg,y,m);
    return f;
}
//部分年利息乘数：y 年 m_start 月初（利息已入账）→ y+1 年 1 月 1 日（利息已入账）
double partial_year_factor(bool is_c,bool neg,long long y,long long m_start)
{
    double f=1.0;
    for (long long m=m_start;m<=12;m++)
        f*=month_factor(is_c,neg,y,m);
    return f;
}
//公历每 400 年循环一次，闰年分布完全一样，所以 400 年的利息乘数是固定值（缓存起来）
double get_cycle_factor(bool is_c,bool neg)
{
    static double cache[2][2]={{-1.0,-1.0},{-1.0,-1.0}};
    int a,b;
    if(is_c)
        a=1;
    else
        a=0;
    if(neg)
        b=1;
    else
        b=0;
    if (cache[a][b]>=0)
        return cache[a][b];
    double f=1.0;
    for (long long y=1;y<=400;y++)
        f*=year_factor(is_c,neg,y);
    cache[a][b]=f;
    return f;
}
//把日期推进到指定日期（必须晚于当前日期）
//跨度小于 12000 年：一天一天走；大于等于 12000 年：分四步批量计算（先把当月走完 → 算完这一年剩下的月份 → 整 400 年循环 → 目标年逐月走）
void advance_to(Date *date,long long day,long long month,long long year)
{
    if (year-date->year<12000||has_time_sensitive_state())
    {
        //跨度不大或存在定期/信用账单时：一天一天走，保证到期和免息事件准确发生
        while (!(date->day==day&&date->month==month&&date->year==year))
        {
            accrue_interest(date);
            add_day(date,1);
            mature_fixed_deposits(date);
            if (date->day==1)
                settle_interest();
        }
        return;
    }
    //第一步：先把当月剩下的天数走完，来到下个月 1 号（利息入账放到第二步）
    long long dim=days_in_month(date->month,date->year);
    long long to_end=dim-date->day+1;
    bulk_accrue(date->year,date->month,to_end);
    date->weekday=(date->weekday+to_end%7)%7;
    date->day=1;
    if (date->month==12){date->month=1;date->year++;}
    else date->month++;
    //第二步：1 号先把上个月利息入账，然后用「部分年利息乘数 + 整 400 年循环」一次性算完整年份
    long long y0=date->year;
    long long m0=date->month;
    long long nf=year-y0-1;   //中间完整跨过的年份个数：从 y0+1 到 year-1
    settle_interest();
    long long q=0,rem=0;
    if (nf>0)
    {
        q=nf/400;
        rem=nf%400;
    }
    for (size_t i=0;i<accounts.size();i++)
    {
        if (accounts[i].account_deposit==0)
            continue;    //余额为 0 时利息也是 0，直接跳过（防止 0 乘无穷大得到 NaN）
        bool is_c=(accounts[i].account_type=="C");
        bool neg=(accounts[i].account_deposit<0);
        double factor=partial_year_factor(is_c,neg,y0,m0);
        if (q>0)
            factor*=pow(get_cycle_factor(is_c,neg),(double)q);
        for (long long k=0;k<rem;k++)
            factor*=year_factor(is_c,neg,y0+1+k);
        accounts[i].account_deposit*=factor;
    }
    //星期几往前推：今年剩下的天数 + 完整年份的天数（400 年正好是 7 的倍数，只需算零头）
    long long dshift=0;
    for (long long m=m0;m<=12;m++)
        dshift+=days_in_month(m,y0);
    if (nf>0)
        dshift+=nf*365+count_leaps(y0+1,nf);
    date->weekday=(date->weekday+dshift%7)%7;
    date->year=year;
    date->month=1;
    date->day=1;
    //第三步：在目标年份里从 1 月一个月一个月走到目标月（每个月 1 号先入账上个月利息）
    while (date->month<month)
    {
        settle_interest();
        long long mdays=days_in_month(date->month,date->year);
        bulk_accrue(date->year,date->month,mdays);
        date->weekday=(date->weekday+mdays%7)%7;
        date->month++;
    }
    //第四步：目标月 1 号先把上个月利息入账，再算 1 号到目标日前一天的利息
    settle_interest();
    long long n=day-1;
    bulk_accrue(date->year,date->month,n);
    date->weekday=(date->weekday+n%7)%7;
    date->day=day;
}
//往后推 days 天：先算出目标日期，再统一调用 advance_to
//用 __int128 防止天数太大时溢出；如果算出的日期超出安全范围就限制在 MAXYEAR 内（这时候余额早就无穷大了，限制不影响结果）
void advance_days(Date *date,long long days)
{
    const long long MAXYEAR=6000000LL;
    if (date->year>MAXYEAR)
    {
        //当前日期已经超出限制范围了（之前 SET_DATE 设过更大的年份）：从限制后的日期接着推，防止溢出
        long long limited_day;
        if(date->day>days_in_month(date->month,MAXYEAR))
            limited_day=days_in_month(date->month,MAXYEAR);
        else
            limited_day=date->day;
        set_date(date,limited_day,date->month,MAXYEAR);
    }
    long long serial=days_from_civil(date->year,date->month,date->day);
    long long total=serial+days;
    long long ty,tm,td;
    civil_from_days(total,&ty,&tm,&td);
    if (ty>MAXYEAR)
    {
        //把目标年份限制住：跨度这么大余额肯定是无穷大，限制只影响年份显示几位数
        ty=MAXYEAR;
        civil_from_days(days_from_civil(ty,1,1)+365,&ty,&tm,&td);  //找一个 MAXYEAR 附近的合法日期
        ty=MAXYEAR;
        td=days_in_month(12,ty-1);
        tm=12;
    }
    advance_to(date,td,tm,ty);
}
//检查字符串是不是合法的正整数（18 位以内不会溢出）
bool parse_positive_integer(string text,long long *value)
{
    if (text.size()==0||text.size()>18)
    {
        return false;
    }
    for(char c:text)
    {
        if (c<'0'||c>'9')
        {
            return false;
        }
    }
    *value=atoll(text.c_str());
    return *value>0;
}
void add_day_command(istringstream &iss)
{
    string text;
    long long days;
    iss>> text;
    if (!parse_positive_integer(text,&days))
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    advance_days(&current_date,days);
    if(!silent_mode){cout<<"1"<<endl;}
    last_op_success=true;
}
void set_date_command(istringstream &iss)
{
    string year_text,month_text,day_text;
    long long year,month,day;
    iss>> year_text >> month_text >> day_text;
    if (!parse_positive_integer(year_text,&year)||!parse_positive_integer(month_text,&month)||!parse_positive_integer(day_text,&day))
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    if (!is_valid_date(day,month,year)||!is_later_date(day,month,year,&current_date))
    {
        if(!silent_mode){cout<<"0"<<endl;}
        last_op_success=false;
        return;
    }
    advance_to(&current_date,day,month,year);
    if(!silent_mode){cout<<"1"<<endl;}
    last_op_success=true;
}
#endif
