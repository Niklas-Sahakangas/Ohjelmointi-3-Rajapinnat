#include "creditaccount.hh"
#include "iostream"

CreditAccount::CreditAccount(const std::string& owner): Account(owner)
{

}

CreditAccount::~CreditAccount()
{

}

bool CreditAccount::take_money(double amount)
{
    if (amount <= 0) {
        return false;
    }
    if (get_accountBalance() - amount < -credit_limit_) {
        std::cout << "ERROR! Cannot take money: credit limit overflow" << std::endl;
    }
    Account::take_money(amount);
    return true;
}

void CreditAccount::print() const
{
    Account::print();
    std::cout << "  ::: Credit limit : " << credit_limit_ << std::endl;
}

void CreditAccount::set_credit_limit(double limit)
{
    credit_limit_ = limit;
}

double CreditAccount::get_credit_limit() const
{
    return credit_limit_;
}
