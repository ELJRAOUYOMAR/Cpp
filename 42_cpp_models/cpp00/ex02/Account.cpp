# include "Account.hpp"
# include <iostream>
# include <ctime>
# include <iomanip>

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

    _displayTimestamp();
    cout << "Index:" << this->_accountIndex
         << "amount:" << this->_amount
         << ";created" << endl; 
}

Account::~Account(void)
{
	_displayTimestamp();
	std::cout <<
	"index:" << this->_accountIndex << ";" <<
	"amount:" << this->checkAmount() << ";" <<
	"closed" <<
	std::endl;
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
    cout << "accounts:" << getNbAccounts() << ";";
    cout << "amounts:" << getTotalAmount() << ";";
    cout << "deposits:" << getNbDeposits() << ";";
    cout << "withdrawals:" << getNbWithdrawals() << endl;
}

void	Account::_displayTimestamp( void ) {
    // Get current time as time_t
    // time(0) or time(NULL) gets the current time as seconds since epoch
    time_t  now = time(0);
    // convert to local time structure
    // localtime() converts to local timezone, gmtime() converts to UTC
    tm *timeinfo = localtime(&now);

    // year is years since 1990, month is 0-11
    int year = timeinfo->tm_year + 1900;
    int month = timeinfo->tm_mon + 1;
    int day = timeinfo->tm_mday;
    int hour = timeinfo->tm_hour;
    int minute = timeinfo->tm_min;
    int second = timeinfo->tm_sec;

    cout << "[" 
        << setfill('0')
        << setw(4) << year 
        << setw(2) << month 
        << setw(2) << day
        << "_" 
        << setw(2) << hour 
        << setw(2) << minute 
        << setw(2) << second
        << "]";
}

void	Account::makeDeposit( int deposit ) {
    _displayTimestamp();
    cout << "index:" << this->_accountIndex << ";"
         << "p_amount" << this->checkAmount() << ";"
         << "deposit" << deposit << ";";
    this->_amount += deposit;               // add to acocunt balance
    this->_nbDeposits++;                    // increment account deposit counter
    Account::_totalAmount += deposit;        // add total amount
    Account::_totalNbDeposits++;            // increment total deposit counter
    
    cout << "amount" << this->checkAmount() << ";"
         << "nb_deposits" << this->_nbDeposits
         << endl;
}

bool	Account::makeWithdrawal( int withdrawal )
{
    Account::_displayTimestamp();

    cout << "index:" << this->_accountIndex << ";"
         << "p_amount" << this->checkAmount() << ";";

    if (this->checkAmount() >= withdrawal)
    {
        this->_amount -= withdrawal;
        this->_nbWithdrawals++;
        this->_totalAmount -= withdrawal;
        this->_totalNbWithdrawals++;
        cout << "withdrawal:" << withdrawal << ";"
             << "amount:" <<  this->checkAmount() << ";"
             << "nb_withdrawals:" << this->_nbWithdrawals
             << endl;
        return true;
    }
    cout << "withdrawals:refused" << endl;
    return false;
    
}

int		Account::checkAmount( void ) const
{
    return this->_amount;
}

void	Account::displayStatus( void ) const
{
    Account::_displayTimestamp();
    cout << "accounts:" << this->_accountIndex << ";";
    cout << "amounts:" << this->checkAmount() << ";";
    cout << "deposits:" << this->_nbDeposits << ";";
    cout << "withdrawals:" << this->_nbWithdrawals << endl;
}
