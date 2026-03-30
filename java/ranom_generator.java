package com.fx.numbers;
 
import java.util.Random;
 
public class RandomNumberGenerator {
 
	static Random rand = new Random();
 
	// Generate random number with given digits
	public static int generate(int digits) {
 
    	if(digits <= 0)
        	return 0;
 
    	int min = (int)Math.pow(10, digits-1);
    	int max = (int)Math.pow(10, digits) - 1;
 
    	return rand.nextInt(max - min + 1) + min;
	}
 
}
