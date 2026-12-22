#include <stdio.h>
#include <math.h>
#include <conio.h>

double Function(double x);
void EnterData(double *a, double *b, double *epsilon, int *ch);

double LeftRectangles(double a, double b, int n);
double RightRectangles(double a, double b, int n);
double Trapezoids(double a, double b, int n);
double Simpsons(double a, double b, int n);

void PrintResults(double a, double b, double epsilon, double exact);
void PrintStep(double I1, int N, double I2, double Delta, double epsilon);
double Calculation(int m, double a, double b, double epsilon, int* out_N);
double CallMethod(int m, double a, double b, int n);
int FindN(int m, double a, double b, double epsilon);

const char* method_names[4] = { "Left Rectangles", "Right Rectangles", "Trapezoids", "Simpson's" };

int main()
{
    double a, b, epsilon;
    int choice;

    EnterData(&a, &b, &epsilon, &choice);

    double exact = ((2.0/3.0)*pow(b, 1.5) + (1.0/3.0)*pow(b, 3)) -
                   ((2.0/3.0)*pow(a, 1.5) + (1.0/3.0)*pow(a, 3));

    int N = 2;
    double result = 0.0;

    switch (choice)
    {
        case 1:
            result = Calculation(0, a, b, epsilon, &N);
            break;

        case 2:
            result = Calculation(1, a, b, epsilon, &N);
            break;

        case 3:
            result = Calculation(2, a, b, epsilon, &N);
            break;

        case 4:
            result = Calculation(3, a, b, epsilon, &N);
            break;
    }

    printf("Result = %.6f | Exact = %.6f | Error = %.6f\n\n",
           result, exact, fabs(result - exact));

    PrintResults(a, b, epsilon, exact);

    printf("\nPress any button to exit...");
    getch();

    return 0;
}

//---------------------------------------------------------------------------------------------------------

double Function(double x)
{
    return sqrt(x) + (x * x); // f(x) = sqrt(x) + x^2
}

//------------------------------------------------------------------------------------------------------

void EnterData(double *a, double *b, double *epsilon, int *ch)
{
    printf("Enter a (>= 0):");
    scanf("%lf", a);
    printf("Enter b ( > a):");
    scanf("%lf", b);

    while (*a < 0 || *a >= *b)
    {
        printf("Interval must satisfy a >= 0 and b > a, try again");
        printf("\nEnter a again:");
        scanf("%lf", a);
        printf("Enter b again:");
        scanf("%lf", b);
    }

    printf("Enter epsilon( from 0.00001 to 0.001):");
    scanf("%lf", epsilon);

    while (*epsilon < 0.00001 || *epsilon > 0.001)
    {
        printf("epsilon must be in range from 0.00001 to 0.001, try again:");
        scanf("%lf", epsilon);
    }

    printf("\n=== CHOOSE INTEGRATION METHOD ===\n");
    printf("1. Left Rectangles\n");
    printf("2. Right Rectangles\n");
    printf("3. Trapezoids\n");
    printf("4. Simpson's (Parabolas)\n");
    printf("Your choice: ");
    scanf("%d", ch);

    while (*ch < 1 || *ch > 4)
    {
        printf("Here only 4 methods, try again:");
        scanf("%d", ch);
    }
}

//------------------------------------------------------------------------------------------------------

double LeftRectangles(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0.0;
    double x = a;
    for (int i = 0; i < n; i++)
    {
        sum += Function(x);
        x += h;
    }
    return sum * h;
}

//------------------------------------------------------------------------------------------------------

double RightRectangles(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0.0;
    double x = a + h;
    for (int i = 1; i <= n; i++)
    {
        sum += Function(x);
        x += h;
    }
    return sum * h;
}

//------------------------------------------------------------------------------------------------------

double Trapezoids(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = (Function(a) + Function(b)) / 2.0;
    double x = a + h;
    for (int i = 1; i < n; i++)
    {
        sum += Function(x);
        x += h;
    }
    return sum * h;
}

//------------------------------------------------------------------------------------------------------

double Simpsons(double a, double b, int n)
{
    if (n % 2 != 0)
        n++;

    double h = (b - a) / n;
    double sum = Function(a) + Function(b);

    for (int i = 1; i < n; i++)
    {
        double x = a + i * h;
        if (i % 2 == 0)
            sum += 2 * Function(x);
        else
            sum += 4 * Function(x);
    }
    return (h / 3.0) * sum;
}

//------------------------------------------------------------------------------------------------------

double CallMethod(int m, double a, double b, int n)
{
    switch (m)
    {
        case 0:
            return LeftRectangles(a, b, n);

        case 1:
            return RightRectangles(a, b, n);

        case 2:
            return Trapezoids(a, b, n);

        case 3:
            return Simpsons(a, b, n);
    }
    return 0.0;
}

//------------------------------------------------------------------------------------------------------

void PrintStep(double I1, int N, double I2, double Delta, double epsilon)
{
    printf("I1=%.6f    N=%d\n", I1, N);
    printf("I2=%.6f    N2=%d\n", I2, N + 2);
    printf("|I2-I1|=%.6f\n", Delta);
    if (Delta > epsilon)
    {
        getch();
        printf("\n");
    }
}

//------------------------------------------------------------------------------------------------------

double Calculation(int m, double a, double b, double epsilon, int* out_N)
{
    printf("\n=== Calculation ===\n");
    printf("Press any button to see the next step...\n\n");

    int N = 2;
    double I1 = CallMethod(m, a, b, N);
    double I2 = CallMethod(m, a, b, N + 2);
    double Delta = fabs(I1 - I2);

    printf("I1=%.6f    N=%d\n", I1, N);
    printf("I2=%.6f    N2=%d\n", I2, N + 2);
    printf("|I2-I1|=%.6f\n", Delta);

    getch();
    printf("\n");

    while (Delta > epsilon && N < 10000)
    {
        N += 2;
        I1 = I2;
        I2 = CallMethod(m, a, b, N + 2);
        Delta = fabs(I1 - I2);

        PrintStep(I1, N, I2, Delta, epsilon);
    }
    printf("Target accuracy reached for %s at N = %d\n", method_names[m], N);

    *out_N = N;
    return CallMethod(m, a, b, N);
}

//------------------------------------------------------------------------------------------------------

int FindN(int m, double a, double b, double epsilon)
{
    int N = 2;
    double I1 = CallMethod(m, a, b, N);
    double I2 = CallMethod(m, a, b, N + 2);
    double Delta = fabs(I1 - I2);

    while (Delta > epsilon && N < 10000)
    {
        N += 2;
        I1 = I2;
        I2 = CallMethod(m, a, b, N + 2);
        Delta = fabs(I1 - I2);
    }
    return N;
}

//------------------------------------------------------------------------------------------------------

void PrintResults(double a, double b, double epsilon, double exact)
{
    printf("\n\n========================= RESULTS =============================================\n");

    int n_cols[] = {10, 20, 40, 80};
    int num_cols = 4;

    printf("%-25s |", "Method");
    for (int i = 0; i < num_cols; i++)
        printf(" n=%-5d |", n_cols[i]);
    printf("     N     |\n");

    printf("--------------------------|");
    for (int i = 0; i < num_cols; i++)
        printf("---------|");
    printf("-----------|\n");

    for (int m = 0; m < 4; m++)
    {
        printf("%-25s |", method_names[m]);

        for (int i = 0; i < num_cols; i++)
        {
            int calc_n = n_cols[i];
            if (m == 3 && calc_n % 2 != 0)
                calc_n++;
            printf(" %7.4f |", CallMethod(m, a, b, calc_n));
        }

        printf(" %9d |\n", FindN(m, a, b, epsilon));
    }

    printf("===============================================================================\n");
    printf("Exact value: %.6f\n", exact);
}
