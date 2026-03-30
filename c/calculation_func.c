#include <stdio.h>
#include <math.h>
 
double add(double a, double b){
	return a + b;
}
 
double subtract(double a, double b){
	return a - b;
}
 
double multiply(double a, double b){
	return a * b;
}
 
double divide(double a, double b){
 
	if(b == 0){
        printf("Division by zero not allowed\n");
    	return 0;
	}
 
	return a / b;
}
 
double modulus(double a, double b){
	return fmod(a,b);
}
 
double power(double a,double b){
	return pow(a,b);
}
 
double square(double a){
	return a*a;
}
 
double cube(double a){
	return a*a*a;
}
 
double average(double a,double b){
	return (a+b)/2;
}
 
int isEven(int a){
 
	if(a%2==0)
    	return 1;
 
	return 0;
}
 
int isOdd(int a){
 
	if(a%2!=0)
    	return 1;
 
	return 0;
}
