int factorial(int n){
 
	int fact = 1;
 
	for(int i=1;i<=n;i++){
    	fact = fact * i;
	}
 
	return fact;
}
 
int max(int a,int b){
 
	if(a>b)
    	return a;
 
	return b;
}
 
int min(int a,int b){
 
	if(a<b)
    	return a;
 
	return b;
}
 
