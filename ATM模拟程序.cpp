#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <stdlib.h>
#include <cstdio>
using namespace std;

class account//用户类
{
public:
	account();
	string getnumber(); //返回用户卡号
	string getname(); //返回用户姓名
	string getid();//返回用户身份证号
	int getmoney(); //返回余额
	int getmoney(int mon);//余额赋值
	void getpassword(string pass);//赋值密码
	string getpassword();//返回密码
	bool isValidId(const string& id);//验证身份证
	int limit = 0;//取款单日金额限制
	double todayinterest = 0.001;//今日利率
private:
	int money;
	string number;//卡号
	string username;//姓名
	string password;//密码
	string id;//身份证号
};


account::account()//注册函数
{
	cout << "请输入账号判断是否需要注册" << endl;
	cin >> number;
	ifstream ifs;
	ifs.open(number + ".txt", ios::in);
	if(number.size() != 19){
			cout<<"输入的卡号不为19位数字哦,请重新输入！"<<endl;
			account();
		}
	else if (!ifs.is_open())
	{
		cout << "无账号，注册中" << endl;
		cout << "哟，办个卡吧，新卡先送10000元！" << endl;
		while (true) {
			cout << "请再次输入你将要注册的账号，19位哦！:";
			string number2;
			cin >> number2;
			if (number.size() == 19&&number==number2) {
				bool isright = true;
				for (char c : number) {
					if (!isdigit(c)) {//作用是是否为十进制数字字符
						isright = false;
						break;
					}
				}

				if (isright) {
					cout << "记好！你的账号是: " << number << endl;
					break;
				}
			}
			cout << "请确认你输入的账号是否是19位数字且两次输入账号是否相同"<<endl;
			cout << endl;
		}
		cout << endl;

		cout << "你叫什么名字？写下来吧：" << endl;
		cin >> username;
		cout << endl;

		while (true) {
			cout << "你的身份证号输入一下，现在都得实名制。" << endl;
			cin >> id;
			if (id.size() == 18) {
				bool isright = true;
				for (char c : id) {
					if (!isdigit(c)) {
						isright = false;
						break;
					}
				}

				if (isright) {
					cout << "输入成功！身份证号是: " << id << endl;
					break;
				}
			}
			cout << "你确定输入的是18位身份证号吗，重新输入吧，不要折磨人家好不好……" << endl;
		}
		cout << endl;

		while (true) {
			cout << "请输入你的密码，6位哦！:";
			cin >> password;
			cout<<"请再次输入以确认密码：";
			string password1;
			cin >> password1;
			if (password.size() == 6&&password==password1) {
				bool isright = true;
				for (char c : password) {
					if (!isdigit(c)) {
						isright = false;
						break;
					}
				}

				if (isright) {
					cout << "记好！你的密码是: " << password << endl;
					break;
				}
			}
			cout << "请确认你输入的密码是否正确，不要折磨人家好不好……" << endl;
		}
		cout << endl;

		money = 10000;
		cout << "卡给你！创建成功啦！" << endl;
		string temp = number + ".txt";
		ofstream ofs(temp);
		ofs << number << endl;
		ofs << username << endl;
		ofs << password << endl;
		ofs << id << endl;
		ofs << money << endl;
	}

	else
	{
		cout << "查到账号，正在跳转登录系统，请稍后！" << endl;
		cout<<endl;
		string data[5];
		for(int j=0;j<6;j++){
		ifs>>data[j];
		}
		number=data[0];
		username=data[1];
		password=data[2];
		id=data[3];
		string mon=data[4];
		money=stoi(mon);
}
}

string account::getnumber()
{
	return number;
}

string account::getname()
{
	return username;
}

string account::getpassword()
{
	return password;
}

string account::getid()
{
	return id;
}

void account::getpassword(string pass)
{
	password = pass;
}

int account::getmoney()
{
	return money;
}

int account::getmoney(int mon)
{
	money = mon;
	return money;
}
//以上均为 为公共部分赋值

class atm
{
public:
	atm();  //构造函数
	atm(account a1);  //用account的一个对象作为参数
	void enter();  //登录
	void display(); //显示
	void deposit(); //存款
	void withdraw(); //收款
	void transfer(); //转账
	void interest(); //付利息
	void changepassword(); //修改密码
	void remaining(); //余额查询
	void exit();//退出
	void deletecard();//退卡
private:
	account a;
};

atm::atm()
{
	
}

atm::atm(account a1)
{
	a = a1;
}

void atm::display()
{
	int a;
	cout << "**************************" << endl;
	cout << "*         cqu银行        *" << endl;
	cout << "*  --------------------  *" << endl;
	cout << "*主菜单:                 *" << endl;
	cout << "*     1 - 查看余额和利息 *" << endl;
	cout << "*     2 - 存款           *" << endl;
	cout << "*     3 - 取款           *" << endl;
	cout << "*     4 - 转账           *" << endl;
	cout << "*     5 - 修改密码       *" << endl;
	cout << "*  --------------------  *" << endl;
	cout << "*     6 - 退出系统       *" << endl;
	cout << "*     7 - 退卡销户       *" << endl;
	cout << "**************************" << endl;
	cout << endl;
	cout << "**请选择你的操作:" << endl;
	while (cin >> a)
	{
		if (6 == a)
		{
			interest();
			exit();
			break;
		}   //跳出循环
		else if(7 == a){
			cout<<"确定要退卡吗？请将你的钱全部转出后再退卡！"<<endl;
			deletecard();
			break;
		}
		switch (a)
		{
		case 1:remaining();
			break;
		case 2:deposit();
			break;
		case 3:withdraw();
			break;
		case 4:transfer();
			break;
		case 5:changepassword();
			break;
		}
		cout << "**************************" << endl;
		cout << "*         cqu银行        *" << endl;
		cout << "*  --------------------  *" << endl;
		cout << "*主菜单：                *" << endl;
		cout << "*     1 - 查看余额和利息 *" << endl;
		cout << "*     2 - 存款           *" << endl;
		cout << "*     3 - 取款           *" << endl;
		cout << "*     4 - 转账           *" << endl;
		cout << "*     5 - 修改密码       *" << endl;
		cout << "*  --------------------  *" << endl;
		cout << "*     6 - 退出系统       *" << endl;
		cout << "*     7 - 退卡销户       *" << endl;
		cout << "**************************" << endl;
		cout << endl;
		cout << "**请选择你的操作:" << endl;
	}
}

void atm::enter()
{
	string number1;
	string temp;
	int t = 0;
	cout << "登录！请再次输入您的卡号：";
	cin >> number1;
	if (a.getnumber() == number1)//判断是否存在本账户
	{
		cout << "你的密码是多少：";
		cin >> temp;
		cout << endl;
		while (a.getpassword() != temp)
		{
			t++;
			if (3 == t)
			{
				cout << "你卡被我吞了哦！" << endl;
				exit();
				break;
			}//锁卡并退出系统

			cout << "不对哦，再输入一遍吧，你还有" << 3 - t << "次机会" << endl;
			cout << "你的密码是多少：" << endl;
			cin >> temp;
		}
		if (a.getpassword() == temp)
		{
			cout << "登录成功啦！欢迎" << a.getname() << "贵宾！" << endl;
			display();
		}//登陆成功
	}
	else {
		cout << "输入账户错误,请重新输入你的卡号。" << endl;
		cout << endl;
		enter();
	}
}

void atm::deposit()//存钱
{
	int m;
	cout << "请输入存款额：   00元" << endl;
	cin >> m;
	cout << endl;
	a.getmoney(a.getmoney() + m * 100);
	cout << "你已经成功存入" << m * 100 << "元" << endl;
	cout << "余额为：" << a.getmoney() << "元" << endl;
	cout << endl;
}

void atm::withdraw()//取钱
{
	int m;
	cout << "请输入取款额：   00元" << endl;
	cout << "提示：单笔最高取出20000元" << endl;
	cout << "您的余额为"<<a.getmoney()<<"元"<<endl;
	cout << "      今天还能取" << 100000 - a.limit << "元" << endl;
	cin >> m;
	while (m * 100 <= 20000) {
		if (a.limit + m * 100 > 100000) {
			cout << "单日取款金额达到上限！" << endl;
			break;
		}
		if (m * 100 <= a.getmoney())
		{
			a.getmoney(a.getmoney() - 100 * m);
			cout << "你已经成功取出" << m * 100 << "元" << endl;
			cout << "余额为：" << a.getmoney() << "元" << endl;
			cout << endl;
			break;
		}
		else {
			cout << "你的钱不够哦！" << endl;
			break;

		} //余额不足则无操作
	}
	while(m*100>20000){
		cout<<"单笔取款金额达到上限！"<<endl;
		cout<<endl;
		break;
	}
}

void atm::changepassword()//修改密码
{
	string temp;
	string temp1;
	string temp2;
	int t = 0;
	cout << "要改密码？那就先把你原来的密码背下来吧：";
	cin >> temp;
	cout << endl;
	while (a.getpassword() != temp)
	{
		t++;
		if (3 == t)
		{
			cout << "原密码你都忘了？你卡没了！" << endl;
			exit();
			break;
		}
		cout << "输错了！重新来一次吧！" << endl;
		cout << "你还有" << 3 - t << "次机会，重新输入吧：";
		cin >> temp;
	}//原密码错误的情况
	if (a.getpassword() == temp)
	{
		cout << "你的新密码是多少：";
		cin >> temp1;
		cout << "重新输入确认下，你的新密码就是这个吗：";
		cin >> temp2;
		if (temp1 == temp2 && temp1.size() == 6)
		{
			a.getpassword(temp1);
			string temp = a.getnumber() + ".txt";
					ofstream ofs(temp);
					ofs << a.getnumber() << endl;
					ofs << a.getname() << endl;
					ofs << a.getpassword() << endl;
					ofs << a.getid() << endl;
					ofs << a.getmoney() << endl;
			cout << "改完啦！记好你的新密码哦！" << endl;
			cout << endl;
		}
		else
		{
			cout << "看来你的新密码还有些问题，重来吧。" << endl;
			cout << endl;
			changepassword();
		}
	}
}

void atm::interest()//支付利息
{
	if(a.getmoney()>=1000){
			int money1;
			money1=a.todayinterest*a.getmoney()+a.getmoney();
			a.getmoney(money1);//正常退出时，若能够支付至少1元，则支付利息
		}
}

void atm::remaining()//显示余额与利息
{
	int b;
	if(a.getmoney()>=1000){
	b = a.getmoney() * a.todayinterest;
	}
	else{
		b=0;
	}//判断是否达到支付利息的最少金额
	cout << "你还有：" << a.getmoney() << "元" << endl;
	cout << "按照当前余额与利率，退出后，我能给你" << fixed << setprecision(0) << b << "元的利息" << endl;
	cout << endl;//参考来源
}

void atm::transfer()//转账
{
	string tonumber;
	string retonumber;
	int p;
	cout << "你要转给谁？把他卡号说一下：";
	while (true) {
		cin >> tonumber;
		cout<<"请确认你要转的账户卡号：";
		cout<<endl;
		cin >> retonumber;
		ifstream ifs;
			ifs.open(tonumber + ".txt", ios::in);
			if (ifs.is_open()&&tonumber!=a.getnumber()&&tonumber==retonumber) 
	    {
			bool isright = true;
			for (char c : tonumber) {
				if (!isdigit(c)) {//作用是是否为十进制数字字符
					isright = false;
					break;
				}
			}

			if (isright) {
				cout << "好的，你要转账的账号是: " << tonumber << endl;
				cout<<endl;
				break;
			}
		}
		cout << "请确认你输入的账号是否正确，且并非自己的卡号." << endl;
		cout<<endl;
		transfer();
	}
	cout << "您当前的余额为"<<a.getmoney()<<"元"<<endl;
	cout << "您可以转账的最大金额为"<<a.getmoney()/101<<setprecision(0)<<"00元"<<endl;
	cout << "您要转    00元，手续费为1%" << endl;
	cin >> p;
	p = p * 100;
	if (p + 0.01* p <= a.getmoney())//计算钱是否足够
	{
		a.getmoney(a.getmoney() - p - p * 0.01);
		ifstream ifs;
		ifs.open(tonumber + ".txt", ios::in);
		string data[5];
		string tousername,topassword,toid;
		int tomoney;
	    for(int j=0;j<6;j++){
		ifs>>data[j];
		}
			tonumber=data[0];
			tousername=data[1];
			topassword=data[2];
			toid=data[3];
			string mon=data[4];
			tomoney=stoi(mon);  //获得转入账号的数据
			
			tomoney=tomoney+p; //修改转入用户金钱数量
		
		string temp = tonumber + ".txt";
		ofstream ofs(temp);
		ofs << tonumber << endl;
		ofs << tousername << endl;
		ofs << topassword << endl;
		ofs << toid << endl;
		ofs << tomoney << endl;//重新创建文档覆盖原有金钱
		
		cout << "你已经成功给他转了" << p << "元" << endl;
		cout << "余额为：" << a.getmoney() << "元" << endl;
		cout << endl;
	}
	else {
		cout << "你的钱不够哦！" << endl;
		cout << endl;
	} //余额不足则无操作
}

void atm::exit()//退出系统
{
	string number=a.getnumber();
	    string temp = number + ".txt";
				ofstream ofs(temp);
				ofs << number << endl;
				ofs << a.getname() << endl;
				ofs << a.getpassword() << endl;
				ofs << a.getid() << endl;
				ofs << a.getmoney() << endl;	//保存数据
		cout << "下次再见咯！" << endl;
}

void atm::deletecard()//退卡
{
	if(a.getmoney()>=100){
		cout<<"你现在不能退卡销户，请使卡内少于100元后再退卡销户"<<endl;
		cout<<"正在为您跳转回页面，请稍后……"<<endl;
		cout<<endl;
		display();
	}
	else{
	int a;
	cout<<"如果你已经决定要退卡销户，请按1"<<endl;
	cout<<"如果你不打算退卡销户，请按2"<<endl;
	
	while (cin >> a)
		{
			if (1 == a)
			{
				cout<<"好的，正在为您办理退卡销户，请稍后……"<<endl;
				cout<<"正在删除数据，请稍后……"<<endl;
				cout<<"感谢您一直以来对cqu银行的支持与信任！来日再会！"	<<endl;
				cout<<"请在下一步检验是否注册时，最后输入一次卡号，确认银行卡是否退卡成功"<<endl;
				cout<<endl;
				string getnumber1;
				account a;
				getnumber1 = a.getnumber();
				const string filename = getnumber1 + ".txt";
				int result=remove(filename.c_str());
				if(result==0){
					cout<<"数据已被删除!"<<endl;
					cout<<endl;
					exit();
				}
				else{
					cout<<"退卡成功！再会！"<<endl;
				}
				break;
			}   //跳出循环
			else if(2 == a)
			{
				cout<<"好的，正在返回系统，请稍后……"<<endl;
				cout<<endl;
				display();
			}
	        }
		}
}

int main(){
	system("color 81");
	atm myatm;
	myatm.enter();
	return 0;
}
