

#include <stdio.h>
#include <string.h>
struct Transaction
{
int id;
char date[11];
char category[20];
double amount;
char note[100];
};
struct Transaction t[500];
int n = 0;
int next = 1;

void save_data()
{
FILE *fp = fopen("expenses.dat", "wb");

if(fp == NULL)  
{  
    printf("File Error!\n");  
    return;  
}  
fwrite(&n, sizeof(int), 1,fp);  
fwrite(&next, sizeof(int),1,fp);  
fwrite(t, sizeof(struct Transaction),n,fp);  
fclose(fp);

}

void load_data()
{
FILE *fp = fopen("expenses.dat", "rb");
if (fp == NULL)
return;
fread(&n, sizeof(int), 1, fp);
fread(&next, sizeof(int), 1, fp);
if (n < 0 || n > 500)
{
n = 0;
next = 1;
fclose(fp);
return;
}
if (fread(t, sizeof(struct Transaction), n, fp) != n)
{
n = 0;
next = 1;
}
fclose(fp);
}

int valid_date(char d[])
{
int y, m, day, i, max;

if (strlen(d) != 10)  
    return 0;  

if (d[4] != '-' || d[7] != '-')  
    return 0;  

for (i = 0; i < 10; i++)  
{  
    if (i == 4 || i == 7)  
        continue;  

    if (d[i] < '0' || d[i] > '9')  
        return 0;  
}  

sscanf(d, "%4d-%2d-%2d", &y, &m, &day);  

if (y < 1 || m < 1 || m > 12)  
    return 0;  
max = 31;  
if (m == 4 || m == 6 || m == 9 || m == 11)  
    max = 30;  
if (m == 2)  
{  
    max = 28;  
    if ((y % 400 == 0) || (y % 4 == 0 && y % 100 != 0))  
        max = 29;  
}  
if (day < 1 || day > max)  
    return 0;  
return 1;

}

void log_expense()
{
if (n >= 500)
{
printf("Storage Full!\n");
return;
}

printf("Enter Date (YYYY-MM-DD): ");  
scanf("%10s", t[n].date);  

if (!valid_date(t[n].date))  
{  
    printf("Invalid Date!\n");  
    return;  
}  

printf("Enter Category: ");  
scanf(" %19[^\n]", t[n].category);  

printf("Enter Amount: ");  

if (scanf("%lf", &t[n].amount) != 1)  
{  
    printf("Invalid Amount!\n");  
    return;  
}  

if (t[n].amount <= 0)  
{  
    printf("Invalid Amount!\n");  
    return;  
}  

printf("Enter Note: ");  
scanf(" %99[^\n]", t[n].note);  

t[n].id = next++;  

n++;  

save_data();  

printf("Expense Added! ID: %d\n", t[n - 1].id);

}

void show_expenses()
{
int i;

printf("\n--- All Expenses ---\n");  

if (n == 0)  
{  
    printf("No Expenses Found!\n");  
    return;  
}  

for (i = 0; i < n; i++)  
{  
    printf("\nID: %d\n", t[i].id);  
    printf("Date: %s\n", t[i].date);  
    printf("Category: %s\n", t[i].category);  
    printf("Amount: %.2lf\n", t[i].amount);  
    printf("Note: %s\n", t[i].note);  
}

}

void filter_by_category()
{
char x[20];
int i, f = 0;

printf("Enter Category: ");  
scanf(" %19[^\n]", x);  

for (i = 0; i < n; i++)  
{  
    if (strcmp(t[i].category, x) == 0)  
    {  
        printf("\nID: %u | Date: %s | Amount: %.2lf\n",  
               t[i].id, t[i].date, t[i].amount);  

        printf("Note: %s\n", t[i].note);  

        f = 1;  
    }  
}  

if (f == 0)  
    printf("No Expense Found!\n");

}

void monthly_summary()
{
char x[8];
double sum = 0;
int i;

printf("Enter Month (YYYY-MM): ");  
scanf("%7s", x);  

if (strlen(x) != 7 || x[4] != '-' ||  
    x[0] < '0' || x[0] > '9' ||  
    x[1] < '0' || x[1] > '9' ||  
    x[2] < '0' || x[2] > '9' ||  
    x[3] < '0' || x[3] > '9' ||  
    x[5] < '0' || x[5] > '9' ||  
    x[6] < '0' || x[6] > '9' ||  
    x[5] != '0' && x[5] != '1' ||  
    (x[5] == '1' && x[6] > '2') ||  
    (x[5] == '0' && x[6] == '0'))  
{  
    printf("Invalid Month!\n");  
    return;  
}  

for(i = 0; i < n; i++)  
{  
    if(strncmp(t[i].date, x, 7) == 0)  
        sum += t[i].amount;  
}  

printf("Total Expense: %.2lf\n", sum);

}

void delete_transaction()
{
int x;
int i, j, f = 0;

printf("Enter Expense ID: ");  
scanf("%d", &x);  

for(i = 0; i < n; i++)  
{  
    if(t[i].id == x)  
    {  
        for(j = i; j < n - 1; j++)  
            t[j] = t[j + 1];  

        n--;  

        save_data();  

        f = 1;  

        printf("Expense Deleted!\n");  
        break;  
    }  
}  

if (f == 0)  
    printf("Expense Not Found!\n");

}

int main()
{
int x;

load_data();  

while (1)  
{  
    printf("\n..........................................\n");  
    printf(".         PERSONAL EXPENSE TRACKER       .\n");  
    printf("..........................................\n");  
    printf("\n1. Add Expense\n");  
    printf("2. Show Expenses\n");  
    printf("3. Search by Category\n");  
    printf("4. Monthly Summary\n");  
    printf("5. Delete Expense\n");  
    printf("6. Exit\n");  

    printf("Enter Choice: ");  
    scanf("%d", &x);  

    switch (x)  
    {  
    case 1:  
        log_expense();  
        break;  

    case 2:  
        show_expenses();  
        break;  

    case 3:  
        filter_by_category();  
        break;  

    case 4:  
        monthly_summary();  
        break;  

    case 5:  
        delete_transaction();  
        break;  

    case 6:  
        save_data();  
        printf("Data Saved. Goodbye!\n");  
        return 0;  

    default:  
        printf("Invalid Choice!\n");  
    }  
}  

return 0;

}