# include "Account.hpp"
# include <iostream>
# include <ctime>

using namespace std;

int Account::_nbAccounts = 0;
int Account::_totalAmount = 0;
int Account::_totalNbDeposits = 0;
int Account::_totalNbWithdrawals = 0;

Account::Account( int initial_deposit )
{
    this->_accountIndex = Account::_nbAccounts;
    this->_amount = initial_deposit;
    this->_nbDeposits = 0;
    this->_nbWithdrawals = 0;
    Account::_totalAmount += this->_amount;
    Account::_nbAccounts += 1;
}


int Account::getNbAccounts( void ) {
    return (Account::_nbAccounts);
}

int	Account::getTotalAmount( void ) {
    return (Account::_totalAmount);
}

int	Account::getNbDeposits( void ) {
    return Account::_totalNbDeposits;
}

int	Account::getNbWithdrawals( void ) {
    return Account::_totalNbWithdrawals;
}

void	Account::displayAccountsInfos( void ) {
    Account::_displayTimestamp();
    cout << "- Number of Accounts: " << getNbAccounts() << endl;
    cout << "- Total of amount: " << getTotalAmount() << endl;
    cout << "- Number of Deposits: " << getNbDeposits() << endl;
    cout << "- Number of Withdrawals: " << getNbWithdrawals() << endl;
}

void	Account::_displayTimestamp( void ) {
    // Get current time as time_t
    // time(0) or time(NULL) gets the current time as seconds since epoch
    time_t  now = time(0);
    // convert to local time structure
    // localtime() converts to local timezone, gmtime() converts to UTC
    tm *timeinfo = localtime(&now);

    // year is years since 1990, month is 0-11
    int year = timeinfo->tm_year + 1990;
    int month = timeinfo->tm_mon + 1;
    int day = timeinfo->tm_mday;
    int hour = timeinfo->tm_hour;
    int minute = timeinfo->tm_min;
    int second = timeinfo->tm_sec;

    cout << "[" << year << month << day
         << "_" << hour << minute << second
         << "]";

}