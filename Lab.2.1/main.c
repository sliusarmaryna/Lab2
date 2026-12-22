#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
 double x, y;
 printf("Enter x:");
 scanf("%lf", &x);

 if( x>= 0.0  &&  x < 2.0)
  {
    y = (2.0*x - 1.0) / (2.0*x + 1.0);
  }
  else if ( x >= 2.0  &&  x < 8.0 )
  {
    y = -x + 1.0;
  }
 else if ( x >= 20.0  &&  x < 50.0 )
  {
    y = 2.0 / (sqrt(x*x*x)+ 1.0) - 5.0*x*x ;
  }
 else if ( x<0.0 || (x>=8.0 &&  x<20.0) ||  x >= 50.0 )
  {
          y = 0.0;
  }

 system("cls");

 printf("x = %lf", x);
 printf("\ny = %lf", y);

 return 0;


}
