package com.fx.math;
 
public class ArithmeticUtils {
 
	// Addition
	public static double add(double a, double b) {
    	return a + b;
	}
 
	// Subtraction
	public static double subtract(double a, double b) {
    	return a - b;
	}
 
	// Multiplication
	public static double multiply(double a, double b) {
    	return a * b;
	}
 
	// Division
	public static double divide(double a, double b) {
 
    	if(b == 0) {
            System.out.println("Cannot divide by zero");
        	return 0;
    	}
 
    	return a / b;
	}
 
	// Modulus
	public static double modulus(double a, double b) {
    	return a % b;
	}
 
	// Power
	public static double power(double a, double b) {
    	return Math.pow(a,b);
	}
 
	// Square
	public static double square(double a) {
    	return a * a;
	}
 
	// Cube
	public static double cube(double a) {
    	return a * a * a;
	}
 
	// Average
	public static double average(double a,double b) {
    	return (a+b)/2;
	}
}
