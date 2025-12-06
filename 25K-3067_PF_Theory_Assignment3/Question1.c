#include <stdio.h>

float installment;
float extrapayment;   
int totalyrs;


float calculateRepayment(float loan, float interestRate, int years)
{
    float pay;


    if (installment > loan){
        pay = loan;
    }
    else{
        pay = installment;
    }    
    
    float extrapay;
    if (extrapayment > (loan - pay)){
        extrapay=(loan - pay);
    }else{
        extrapay=extrapayment;
    } 

    float totalpay = pay + extrapay;

    float nextloan = (loan - totalpay) * (1 + interestRate);

   
    if (loan <= 0 || years <= 0)
    {
        printf("Year %d: Remaining Loan = %.2f\n",
               totalyrs - years + 1, loan);
        return 0;
    }

    printf("Year %d: Remaining Loan = %.2f\n",
           totalyrs - years + 1, nextloan);

    return totalpay + calculateRepayment(nextloan, interestRate, years - 1);
}

int main()
{
    float loan = 0, interestrate = 0;
    int years = 0;

    printf("How much loan is taken, what is the annual interest rate, and over how many years?\n");
    scanf("%f %f %d", &loan, &interestrate, &years);

    totalyrs = years;

    printf("How much are the fixed installments?\n");
    scanf("%f", &installment);

    printf("Enter any extra yearly payment:\n");
    scanf("%f", &extrapayment);

    float total = calculateRepayment(loan, interestrate, years);

    printf("Total paid over %d years = %.2f\n", totalyrs, total);

    return 0;
}
