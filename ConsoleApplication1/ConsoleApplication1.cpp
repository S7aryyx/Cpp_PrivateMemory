#include <iostream>
#include <string>
#include <limits>

using namespace std;

class BankAccount
{
private:
	string accountNumber;
	string fullname;
	double balance;
	bool isActive;

	bool isValidAmount(double amount)
	{
		return amount > 0 && amount <= 1000000;
	}
public:
	BankAccount()
	{
		accountNumber = "UNKOWN";
		fullname = "UNKOWN UNKOWN UNKOWN";
		balance = 0.0;
		isActive = false;
		cout << "\nСоздан пустой счёт" << endl;
	}

	BankAccount(string n_accNumber, string n_fullname, double n_balance)
	{
		setAccountNumber(n_accNumber);
		setFullname(n_fullname);
		setBalance(n_balance);
		isActive = true;

		cout << "Создан и привязан счёт " << accountNumber << " на имя " << fullname << endl;
	}

	~BankAccount()
	{
		cout << "\nСчёт удалён" << endl;
	}

	string getAccountNumber()
	{
		return accountNumber;
	}
	void setAccountNumber(string c_accNumber)
	{
		accountNumber = c_accNumber;
	}
	string getFullname()
	{
		return fullname;
	}
	void setFullname(string c_fullname)
	{
		if (!c_fullname.empty() && c_fullname.length() < 300)
		{
			fullname = c_fullname;
		}
		else
		{
			cout << "Недопустимое имя" << endl;
			fullname = "UNKOWN UNKOWN UNKOWN";
		}

		fullname = c_fullname;
	}
	double getBalance()
	{
		return balance;
	}
	void setBalance(double c_balance)
	{
		if (isValidAmount(c_balance))
		{
			balance = c_balance;
		}
		else
		{
			cout << "Недопустимая сумма" << endl;
		}
	}
	bool getAccStatus()
	{
		return isActive;
	}
	void setAccStatus(int code)
	{
		if (code == 0)
		{
			isActive = false;

		}
		else if (code == 1)
		{
			isActive = true;
		}
		else
		{
			cout << "Недопустимый код статуса" << endl;
			isActive = false;
		}
	}

	bool withdraw(double withdraw_amount)
	{
		if (isActive)
		{
			if (isValidAmount(withdraw_amount) && withdraw_amount <= balance)
			{
				balance -= withdraw_amount;
				cout << "Вы сняли " << withdraw_amount << ". Текущий баланс: " << balance << endl;
				return true;
			}
			else
			{
				cout << "Недопустимая сумма для снятия" << endl;
				return false;
			}
		}
		else
		{
			cout << "Счёт не активен" << endl;
			return false;
		}
	}

	bool deposit(double deposit_amount)
	{
		if (isActive)
		{
			if (isValidAmount(deposit_amount))
			{
				balance += deposit_amount;
				cout << "Вы внесли " << deposit_amount << ". Текущий баланс: " << balance << endl;
				return true;
			}
			else
			{
				cout << "Недопустимая сумма для внесения" << endl;
				return false;
			}
		}
		else
		{
			cout << "Счёт не активен" << endl;
			return false;
		}
	}

	void closeAccount()
	{
		if (isActive)
		{
			isActive = false;
			cout << "Счёт " << accountNumber << "закрыт";
		}
		else
		{
			cout << "Счёт уже закрыт" << endl;
		}
	}
	void DisplayData()
	{
		if (isActive)
		{
			cout << "\nИнформация о счёте:" << endl;
			cout << "Номер счёта :" << this->getAccountNumber() << endl;
			cout << "Имя владельца: " << this->getFullname() << endl;
			cout << "Баланс: " << this->getBalance() << endl;
		}
		else
		{
			cout << "Счёт не активен" << endl;
		}
	}
	//Безопасное копирование данных

	BankAccount(const BankAccount& other)
	{
		this->accountNumber = other.accountNumber + "_COPY";
		this->fullname = other.fullname;
		this->balance = other.balance;
		this->isActive = other.isActive;
		cout << "Выполнено копирование счёта" << endl;
	}


	BankAccount& operator=(const BankAccount& other)
	{
		if (this != &other)
		{
			this->accountNumber = other.accountNumber;
			this->fullname = other.fullname;
			this->balance = other.balance;
			this->isActive = other.isActive;

			cout << "Выполнено присваивание счёта" << endl;
		}
		return *this;
	}
};
int main()
{
	setlocale(0, "");

	BankAccount acc1("123456789", "Иванов Иван Иванович", 5000.0);

	BankAccount acc2; //Пустой счёт

	acc1.DisplayData();

	acc2 = acc1; //Копирование данных из acc1 в acc2

	acc2.DisplayData();
};