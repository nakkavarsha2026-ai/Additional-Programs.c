#include <stdio.h>
#include <time.h>
int main()
{
    int dd, dm, dy, cd, cm, cy, days, months, years;
    int month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    cd = tm->tm_mday;
    cm = tm->tm_mon + 1;
    cy = tm->tm_year + 1900;
    printf("Enter date of birth (dd mm yyyy): ");
    scanf("%d %d %d", &dd, &dm, &dy);

    /* leap year: February has 29 days */
    if ((dy % 4 == 0 && dy % 100 != 0) || dy % 400 == 0)
        month[1] = 29;

    if (dm < 1 || dm > 12 || dd < 1 || dd > month[dm - 1])
    {
        printf("Invalid date\n");
        return 0;
    }

    if (dy > cy || (dy == cy && dm > cm) || (dy == cy && dm == cm && dd > cd))
    {
        printf("Date of birth cannot be in the future\n");
        return 0;
    }

    /* February of the current year */
    month[1] = ((cy % 4 == 0 && cy % 100 != 0) || cy % 400 == 0) ? 29 : 28;
    years = cy - dy;
    months = cm - dm;
    days = cd - dd;

    if (days < 0) /* borrow from the previous month */
    {
        months--;
        days = days + month[(cm + 10) % 12];
    }

    if (months < 0) /* borrow from the previous year */
    {
        years--;
        months = months + 12;
    }

    printf("Age: %d years %d months %d days\n", years, months, days);
    if (dm == cm && dd == cd)
        printf("Happy Birthday!\n");

    return 0;
}
  



    