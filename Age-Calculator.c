#include<ctype.h>
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

// sizeof input idexes
#define DATE_SIZE_FORMAT 10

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
char *user_input();
bool check_input_date_validation(const char user_date[]);
void current_date(Date *current);
bool check(const char date[]);
size_t local_user_date(char user_date[]);
void dates(Date *date, size_t local_date);
date_status check_date(const Date *date);
date_status check_life_status(const Date *date, const Date current_date);
void report_date_status(date_status status);
void calculate_person_date(Date *date, Date current_date);
size_t dmonth(size_t month, size_t year);


int main(void)
{
	// take current date (day, month, year)
	Date mean_time_date;
	current_date(&mean_time_date);

	// take user input
	char *user_date = user_input();
	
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
	
	if(check_life_status(&date, mean_time_date) != DATA_OK)
	{
		return 1;
	}
	
	// calculate person date	
	calculate_person_date(&date, mean_time_date);
	
	// print person date
	printf("  Age:\n  %02zu years %02zu months %02zu days\n", date.year, date.month, date.day);
}

//take user input
char *user_input()
{
	// take user input
	static char user_date[DATE_SIZE_FORMAT];

	// check user input
	do
	{
	printf(" Enter your date like this YYYY/MM/DD ");	scanf("%10s", user_date);
	}
	while(!check_input_date_validation(user_date));

	// return input value
	return user_date;
}

// check valid input
bool check_input_date_validation(const char user_date[])
{
	if(check(user_date) && strlen(user_date) == DATE_SIZE_FORMAT && user_date[4] == '/' && user_date[7] == '/')
	{
		return true;
	}
	return false;
}

// take curren day month year 
void current_date(Date *current)
{
	time_t t;
	struct tm *tm_info;
	// take date in seconds
	time(&t);
	// transformation into a understandable date
	tm_info = localtime(&t);
	// extraction date
	current->day = tm_info->tm_mday;
	current-> month = tm_info->tm_mon + 1;
	current->year = tm_info->tm_year + 1900;
}

// check if input is numeric
bool check(const char date[])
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
	if(date->day > dmonth(date->month, date->year) || date->day <= 0)
	{
		return ERR_INVALID_DAY;
	}
	return DATA_OK;
}

// check person life state
date_status check_life_status(const Date *date, const Date current_date)
{
	// check the year
	if(current_date.year < date->year)
	{
			printf(" You have not borned yet D)\n (double check the year)\n");
			return ERR_NOT_BORN_YET;
	}
	else if(current_date.year == date->year && current_date.month < date->month)
	{
		printf(" You have not borned yet D)\n (double check the year)\n");
			return ERR_NOT_BORN_YET;
	}
	
	// check the month
	if(current_date.month == date->month && current_date.day < date->day && current_date.year == date->year)
	{
			printf(" You have not borned yet D)\n (double check the month)\n");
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
        printf(" day is not available, Day must be between 1 and 31 and between 28 - 29 for FEB.\n");

        case DATA_OK:

        break;
    }
}

// calculate person date
void calculate_person_date(Date *date, Date current_date)
{
	// intialize variables
	size_t day = date->day;
	size_t month = date->month;
	size_t year = date->year;
	
	// check for borrowing
	if(current_date.day < day)
	{
		current_date.month--;
		current_date.day += dmonth(current_date.month, current_date.year);
	}
	
	if(current_date.month < month)
	{
		current_date.year--;
		current_date.month += 12;
	}
	
	// calculate person birth date
	year = current_date.year - year;
	month = current_date.month - month;
	day = current_date.day - day;
	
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