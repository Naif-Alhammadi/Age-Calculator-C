#include<ctype.h>
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

// take the last two digits of the date variable
const size_t DIGITS = 100;

// separate date to (year, month, day)
typedef struct
{
	size_t year;
	size_t month;
	size_t day;
} Date;

// message reporter
typedef enum
{
    DATA_OK,
    ERR_INVALID_YEAR,
    ERR_INVALID_MONTH,
    ERR_INVALID_DAY,
    ERR_NOT_BORN_YET
} date_status;

// function prototypes
bool check(char date[]);
size_t local_user_date(char user_date[]);
void dates(Date *date, size_t local_date);
date_status check_date(const Date *date);
date_status check_life_status(const Date *date, size_t cyear, size_t cmonth, size_t cday);
void report_date_status(date_status status);
void calculate_person_date(Date *date, size_t cyear, size_t cmonth, size_t cday);
size_t dmonth(size_t month, size_t year);


int main(void)
{
	// take current date
	time_t t;
	struct tm *tm_info;
	// take date in seconds
	time(&t);
	// transformation into a understandable date
	tm_info = localtime(&t);
	// extraction date
	size_t current_day = tm_info->tm_mday;
	size_t current_month = tm_info->tm_mon + 1;
	size_t current_year = tm_info->tm_year + 1900;
	
	
	// take user date
	char user_date [20];
	// check user input
	do
	{
	printf(" Enter your date like this YYYY/MM/DD ");	scanf("%s", user_date);
	}
	while(!check(user_date) || strlen(user_date) != 10 || user_date[4] != '/' || user_date[7] != '/');
	
	// take the user date into a variable
	size_t local_date = local_user_date(user_date);
	
	// take the variable into (year, month, day)
	Date date;
	dates(&date, local_date);
	
	// check avilable date
	if(check_date(&date) != DATA_OK)
	{
        report_date_status(check_date(&date));
		return 1;
	}
	
	if(check_life_status(&date, current_year, current_month, current_day) != DATA_OK)
	{
        report_date_status(check_life_status(&date, current_year, current_month, current_day));
		return 1;
	}
	
	// calculate person date	
	calculate_person_date(&date, current_year, current_month, current_day);
	
	// print person date
	printf("  Age:\n  %02zu years %02zu months %02zu days\n", date.year, date.month, date.day);
	
}

// check if input is numeric
bool check(char date[])
{
	for(int i=0, n = strlen(date); i < n; i++)
	{
		// skip the speicial / character
		if(date[i] == '/')
		{
			continue;
		}
		// if any input is not a digit
		else if (!isdigit(date[i]))
		{
			return false;
		}
	}
	// if all of inputs are digits
	return true;
}

// take the user date into a variable
size_t local_user_date(char user_date[])
{
	// reserve a memory location for the digits without the special character (/)
	char *temp = (char *) malloc(sizeof(char));
	
	// if something with the memory went wrong
	if(temp == NULL)
	{
		return 1;
	}
	
// for the temp variable
size_t tmp = 0;
	
for(size_t i = 0, n = strlen(user_date); i < n; i++)
{
	// skip the speical character
	if(user_date[i] == '/')
	{
		continue;
	}
	
	// add to the new memory
	temp[tmp++] = user_date[i];
}

// for the string ending
temp[tmp] = '\0';

// convert from strings to numbers
size_t local_date = atoi(temp);

// hand the memory back
free(temp);

// return the row date
return local_date;
}

// take the variable into (year, month, day)
void dates(Date *date, size_t local_date)
{
	// take day, month, year to its variable from the row date
	date->day = local_date % DIGITS;
	local_date /= DIGITS;
	date->month = local_date % DIGITS;
	local_date /= DIGITS;
	date->year = local_date;
}

// check avilable date
date_status check_date(const Date *date)
{
	// check year
	if(date->year < 1900)
	{
		return ERR_INVALID_YEAR;
	}
	
	// check month
	if(date->month > 12 || date->month <= 0)
	{
		return ERR_INVALID_MONTH;
	}
	
	// check day
	if(date->day >= 31 || date->day <= 0)
	{
		return ERR_INVALID_DAY;
	}
	return DATA_OK;
}

// check person life state
date_status check_life_status(const Date *date, size_t cyear, size_t cmonth, size_t cday)
{
	// check the year
	if(cyear < date->year)
	{
			printf(" You have not borned yet D)\n (double check the year)\n");
			return ERR_NOT_BORN_YET;
	}
	else if(cyear == date->year && cmonth < date->month)
	{
		printf(" You have not borned yet D)\n (double check the year)\n");
			return ERR_NOT_BORN_YET;
	}
	
	// check the month
	if(cmonth == date->month && cday < date->day)
	{
			printf(" You have not borned yet D)\n (double check the year)\n");
			return ERR_NOT_BORN_YET;
	}
	return DATA_OK;
}

// report date status
void report_date_status(date_status status)
{
    switch(status)
    {
        case ERR_INVALID_YEAR:
        printf(" Year is not available, Year must be 1900 or later.\n");
        break;

        case ERR_INVALID_MONTH:
        printf(" Month is not available, Month must be between 1 and 12.\n");
        break;

        case ERR_INVALID_DAY:
        printf(" day is not available, Day must be between 1 and 31.\n");

        case DATA_OK:

        break;
    }
}

// calculate person date
void calculate_person_date(Date *date, size_t cyear, size_t cmonth, size_t cday)
{
	// intialize variables
	size_t day = date->day;
	size_t month = date->month;
	size_t year = date->year;
	
	// check for borrowing
	if(cday < day)
	{
		cmonth--;
		cday += dmonth(cmonth, cyear);
	}
	
	if(cmonth < month)
	{
		cyear--;
		cmonth += 12;
	}
	
	// calculate person birth date
	year = cyear - year;
	month = cmonth - month;
	day = cday - day;
	
	// revaluation
	date->day = day;
	date->month = month;
	date->year = year;
}


// determind how many days are there in each month 
size_t dmonth(size_t month, size_t year)
{
	size_t days = 0;
	switch (month)
	{
		// months where days are 31
		case 1: case 3: case 5: case 7: case 8: case 10: case 12:
			days = 31;
			break;
			
		// months where days are 30
		case 4: case 6: case 9: case 11:
			days = 30;
			break;
		
		// check for a leap year
		case 2:
			if(year % 400 == 0)
				days = 29;
			else if(year % 4 == 0 && year % 100 != 0)
				days = 29;
			else
				days = 28;	
			break;	
	}
	// return how many days are there in the current month
	return days;
}