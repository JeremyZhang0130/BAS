#ifndef TIMEINTEREST_H_INCLUDED
#define TIMEINTEREST_H_INCLUDED
#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <cmath>
#include "Account.h"
using namespace std;
typedef struct{
    long long day;
    long long month;
    long long year;
    int weekday;
}Date;

const double SAR=1.15;    //储蓄账户年利率
const double CAR=2.25;     //信用账户年利率
const double CDR=0.05;      //信用账户余额为负时的日利率
//全固定一下省的麻烦
int calendar[12]={31,28,31,30,31,30,31,31,30,31,30,31};
string weekday[7]={"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
string month_name[12]={"January","February","March","April","May","June","July","August","September","October","November","December"};
extern Date current_date;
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
    long long week=(day+(13*adjusted_month+8) / 5+adjusted_year+adjusted_year / 4-adjusted_year / 100+adjusted_year / 400) % 7;    //0对应星期日
    date->weekday=(week+6) % 7;    //转换为以星期一为0的下标
}
void show_date(Date *date)
{
    cout<<weekday[date->weekday]<<","<<month_name[date->month-1]<<" "<<date->day<<","<<date->year<<endl;
    last_op_success=true;
}
//单个账户某一天的利息
double daily_interest_amount(account *acc,Date *date)
{
    double rate;
    if (acc->account_type=="C" && acc->account_deposit<0)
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
//每月把上个月累计的利息加入本金
void settle_interest()
{
    for (int i=0; i<accounts.size(); i++)
    {
        accounts[i].account_deposit+=accounts[i].p_interest;
        accounts[i].p_interest=0;
    }
}
//每天结束时，按当日余额计算当日利息，暂不加入本金
void accrue_interest(Date *date)
{
    for (int i=0; i<accounts.size(); i++)
    {
        accounts[i].p_interest+=daily_interest_amount(&accounts[i],date);
    }
}
//给所有账户按下个月(ym:年月)的日利率批量计息 days 天（余额不变，等价逐天累加）
void bulk_accrue(long long y,long long m,long long days)
{
    for (int i=0; i<accounts.size(); i++)
    {
        double rate;
        if (accounts[i].account_type=="C" && accounts[i].account_deposit<0)
            rate=CDR/100;
        else if (accounts[i].account_type=="C")
            rate=CAR/100.0/days_in_year(y);
        else
            rate=SAR/100.0/days_in_year(y);
        accounts[i].p_interest+=accounts[i].account_deposit*rate*days;
    }
}
//公历日期序号换算（1970-1-1 为第0天），用于 O(1) 换算大跨度日期
long long days_from_civil(long long y,long long m,long long d)
{
    y-=m<=2;
    long long era=(y>=0?y:y-399)/400;
    long long yoe=y-era*400;
    long long doy=(153*(m+(m>2?-3:9))+2)/5+d-1;
    long long doe=yoe*365+yoe/4-yoe/100+doy;
    return era*146097+doe-719468;
}
void civil_from_days(long long z,long long *y,long long *m,long long *d)
{
    z+=719468;
    long long era=(z>=0?z:z-146096)/146097;
    long long doe=z-era*146097;
    long long yoe=(doe-doe/1460+doe/36524-doe/146096)/365;
    long long yy=yoe+era*400;
    long long doy=doe-(365*yoe+yoe/4-yoe/100);
    long long mp=(5*doy+2)/153;
    long long dd=doy-(153*mp+2)/5+1;
    long long mm=mp+(mp<10?3:-9);
    *y=yy+(mm<=2);
    *m=mm;
    *d=dd;
}
//[1,y] 中闰年的个数（公历规则）
long long g_leaps(long long y)
{
    return y/4-y/100+y/400;
}
//[y0, y0+n) 中闰年的个数（y>=1）
long long count_leaps(long long y0,long long n)
{
    if (n<=0)
        return 0;
    return g_leaps(y0+n-1)-g_leaps(y0-1);
}
//某月单月复利因子（1+日利率*当月天数）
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
//整年复利因子：y年1月1日（已结算）-> y+1年1月1日（已结算）
double year_factor(bool is_c,bool neg,long long y)
{
    double f=1.0;
    for (int m=1;m<=12;m++)
        f*=month_factor(is_c,neg,y,m);
    return f;
}
//部分年因子：y年 m_start 月初（已结算）-> y+1年1月1日（已结算）
double partial_year_factor(bool is_c,bool neg,long long y,long long m_start)
{
    double f=1.0;
    for (long long m=m_start;m<=12;m++)
        f*=month_factor(is_c,neg,y,m);
    return f;
}
//400年一个公历周期，闰年分布完全重复，整周期复利因子为常数（缓存）
double get_cycle_factor(bool is_c,bool neg)
{
    static double cache[2][2]={{-1.0,-1.0},{-1.0,-1.0}};
    int a=is_c?1:0,b=neg?1:0;
    if (cache[a][b]>=0)
        return cache[a][b];
    double f=1.0;
    for (long long y=1;y<=400;y++)
        f*=year_factor(is_c,neg,y);
    cache[a][b]=f;
    return f;
}
//推进到指定日期（必须严格晚于当前日期）
//跨度 < 12000 年：逐天推进（与已验证的旧实现浮点行为一致）
//跨度 >= 12000 年：分四段批量（完成当月 -> 部分年 -> 400年周期 -> 目标年内整月+零头）
void advance_to(Date *date,long long day,long long month,long long year)
{
    if (year-date->year<12000)
    {
        //中小跨度：逐天推进，语义与逐天验证版完全一致
        while (!(date->day==day&&date->month==month&&date->year==year))
        {
            accrue_interest(date);
            add_day(date,1);
            if (date->day==1)
                settle_interest();
        }
        return;
    }
    //第一步：完成当前月（当天计到月末），到下月1号（结算推迟到第二步月初做）
    long long dim=days_in_month(date->month,date->year);
    long long to_end=dim-date->day+1;
    bulk_accrue(date->year,date->month,to_end);
    date->weekday=(date->weekday+to_end%7)%7;
    date->day=1;
    if (date->month==12){date->month=1;date->year++;}
    else date->month++;
    //第二步：月初结算上月，然后部分年因子 + 完整年份批量（400年周期）
    long long y0=date->year;
    long long m0=date->month;
    long long nf=year-y0-1;   //完整年份个数：y0+1 .. year-1
    settle_interest();
    long long q=0,rem=0;
    if (nf>0)
    {
        q=nf/400;
        rem=nf%400;
    }
    for (int i=0;i<accounts.size();i++)
    {
        if (accounts[i].account_deposit==0)
            continue;    //零余额利息恒为0，跳过（防止0*inf=nan）
        bool is_c=(accounts[i].account_type=="C");
        bool neg=(accounts[i].account_deposit<0);
        double factor=partial_year_factor(is_c,neg,y0,m0);
        if (q>0)
            factor*=pow(get_cycle_factor(is_c,neg),(double)q);
        for (long long k=0;k<rem;k++)
            factor*=year_factor(is_c,neg,y0+1+k);
        accounts[i].account_deposit*=factor;
    }
    //星期推进：当前月剩余天数 + 完整年份天数（400年周期恰为7的倍数天，只需算余数）
    long long dshift=0;
    for (long long m=m0;m<=12;m++)
        dshift+=days_in_month(m,y0);
    if (nf>0)
        dshift+=nf*365+count_leaps(y0+1,nf);
    date->weekday=(date->weekday+dshift%7)%7;
    date->year=year;
    date->month=1;
    date->day=1;
    //第三步：目标年内从1月整月推进到目标月（每月首结算上月）
    while (date->month<month)
    {
        settle_interest();
        long long mdays=days_in_month(date->month,date->year);
        bulk_accrue(date->year,date->month,mdays);
        date->weekday=(date->weekday+mdays%7)%7;
        date->month++;
    }
    //第四步：目标月1号先结算上月，再计1号到目标日前一天
    settle_interest();
    long long n=day-1;
    bulk_accrue(date->year,date->month,n);
    date->weekday=(date->weekday+n%7)%7;
    date->day=day;
}
//推进 days 天：换算成目标日期后统一走 advance_to
//用 __int128 防止极大 days 的序号加法溢出；当前日期或目标日期超出安全范围时
//把日期钳位到 MAXYEAR 内（此量级下余额早已 inf，钳位不改变任何计息/输出结果类别）
void advance_days(Date *date,long long days)
{
    const long long MAXYEAR=6000000LL;
    if (date->year>MAXYEAR)
    {
        //当前日期已在钳位区外（此前 SET_DATE 设过更大年份）：本次推进无实际意义，
        //仅按钳位后的日期推进，防止 days_from_civil 溢出
        set_date(date,date->day>days_in_month(date->month,MAXYEAR)?days_in_month(date->month,MAXYEAR):date->day,date->month,MAXYEAR);
    }
    long long serial=days_from_civil(date->year,date->month,date->day);
    __int128 total=(__int128)serial+(__int128)days;
    long long ty,tm,td;
    civil_from_days((long long)total,&ty,&tm,&td);
    if (ty>MAXYEAR)
    {
        //钳位目标年：余额在此跨度下必然 inf，钳位只影响年份显示位数
        ty=MAXYEAR;
        civil_from_days(days_from_civil(ty,1,1)+365,&ty,&tm,&td);  //取 MAXYEAR+1 附近的合法日
        ty=MAXYEAR;
        td=days_in_month(12,ty-1);
        tm=12;
    }
    advance_to(date,td,tm,ty);
}
//判断字符串是否为合法的正整数写法（与 >>long long 语义一致：18位内必不溢出）
bool parse_positive_integer(string text,long long *value)
{
    if (text.size()==0||text.size()>18)
    {
        return false;
    }
    for (int i=0; i<text.size(); i++)
    {
        if (text[i]<'0'||text[i]>'9')
        {
            return false;
        }
    }
    *value=atoll(text.c_str());
    return *value>0;
}
void add_day_command(istringstream& iss)
{
    string text;
    long long days;
    iss>> text;
    if (!parse_positive_integer(text,&days))
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    advance_days(&current_date,days);
    cout<<"1"<<endl;
    last_op_success=true;
}
void set_date_command(istringstream& iss)
{
    string year_text,month_text,day_text;
    long long year,month,day;
    iss>> year_text >> month_text >> day_text;
    if (!parse_positive_integer(year_text,&year)||!parse_positive_integer(month_text,&month)||!parse_positive_integer(day_text,&day))
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    if (!is_valid_date(day,month,year)||!is_later_date(day,month,year,&current_date))
    {
        cout<<"0"<<endl;
        last_op_success=false;
        return;
    }
    advance_to(&current_date,day,month,year);
    cout<<"1"<<endl;
    last_op_success=true;
}
#endif
