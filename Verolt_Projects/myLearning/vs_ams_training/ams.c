// //problem 1
// #include<stdio.h>
// #define add(a,b)(a+b)
// #define sub(a,b)(a-b)
// #define mul(a,b)(a*b)
// #define div(a, b) ((b) != 0 ? ((float)(a) / (b)) : 0)

// int main(){
//     int c,d,ADD,SUB,MUL,DIV;
//     printf("enter any 2 number-> ");
//     scanf("%d %d",&c,&d);
//     ADD=add(c,d);
//     SUB=sub(c,d);
//     MUL=mul(c,d);
//     DIV=div(c,d);
//     printf("\nSUM: %d",ADD);
//     printf("\nSUB: %d",SUB);
//     printf("\nMUL: %d",MUL);
//     printf("\nQOU: %.2f ",DIV);
//     return 0;
// }

/*****************************************************************************/
// problem 2
// #include<stdio.h>
// #define DEBUG 
// int main(){
//     printf("debugging start...\n");

//     #ifdef DEBUG
//         printf("debug enabled \n");
//     #else
//         printf("debug disabled \n");
//     #endif

//     printf("debug running...\n");
//     return 0;
// }

/*****************************************************************************/
// //problem 3
// #include<stdio.h>
// #include<math.h>
// #define square(a) (sqrt(a))
// #define MIN(c,d) ((c<d)?c:d)
// int main(){
//     double a;
//     int c,d,min;
//     printf("enter any number-> ");
//     scanf("%lf",&a);
//     printf("SQUARE: %lf",square(a));

//     printf("\nenter any 2 number-> ");
//     scanf("%d %d ",&c,&d);
//     min=MIN(c,d);
//     printf("\nMIN: %d",min);
//     return 0;
// }

/*****************************************************************************/
// //problem 4

// #include<stdio.h>
// #define FEATURE_A_ENABLED
// #define FEATURE_B_ENABLED

// void performA(){
//     #ifdef FEATURE_A_ENABLED
//         printf("Feature A is Enabled.\n");
//     #else
//         printf("Feature A is Disabled.\n");
        
//     #endif

// }
// void performB(){
//     #ifdef FEATURE_B_ENABLED
//         printf("Feature B is Enabled.\n");
//     #else
//         printf("Feature B is Disabled.\n");
//     #endif
// }

// int main(){
//     int ch;
//     printf("enter the selection you want to toggle-> ");
//     scanf("%d",&ch);
//     switch (ch)
//     {
//     case 1:
//         performA();
//         break;
    
//     case 2:
//         performB();
//         break;

//     default:
//         break;
//     }

// return 0;
// }

/*****************************************************************************/
// //problem 5

// #include<stdio.h>

// #ifdef _WIN32
// #define Platform_win
// #elif __linux__
// #define Platform_lin
// #else
// #error Unknown
// #endif

// #ifdef Platform_win
// #define funct wind_func()
// #define plat_head "windows.h"
// #include<windows.h>

// void wind_func(){
//     printf("this is windows function.\n");
// }

// #elif Platform_lin
// #define funct linux_func()
// #define plat_head "unistd.h"

// void linux_func(){
//     printf("this is linux function.\n");
// }

// #endif
// int main(){
//     funct;
//     return 0;

// }

/*****************************************************************************/
// //problem 6

// #include<stdio.h>

// int main(){
//     int x;
//     int *p=&x;
//     *p=10;

//     printf(" printing value of x (directly)-> %d\n",x);
//     printf(" printing value of x (indirectly/pointer)-> %d\n",*p);
//     return 0;
// }

/*****************************************************************************/
//problem 7

// #include <stdio.h>

// void swap(int *x, int *y){
//     int temp=*x;
//     *x=*y;
//     *y=temp;
// }
// int main(){
//     int num1=20, num2=30;
//     printf("before swapping num1-> %d and num2-> %d\n",num1,num2);
//     swap(&num1,&num2);
//     printf("after swapping num1-> %d and num2-> %d\n",num1,num2);
//     return 0;
// }

/*****************************************************************************/
//problem 8

// #include <stdio.h>

// int main(){
//     int arr[]={1,2,3,4,5,6};
//     int size=sizeof(arr)/sizeof(arr[0]);
//     int *p=arr;
//     printf("array elements are: ");
//     for (int i = 0; i < size; i++)
//     {
//         printf("%d ",*p);
//         p++;
//     }
//     return 0;
// }

/*****************************************************************************/
//problem 9

// #include <stdio.h>
// int main(){
//     int arr[]={1,2,3,4,5,6};
//     int size=sizeof(arr)/sizeof(arr[0]);
//     int *p=arr+(size -1);
//     printf("array elements in reverse are: ");
//     for (int i = 0; i < size; i++)
//     {
//         printf("%d ",*p);
//         p--;
//     }
//     return 0;
// }

// /*******************************************************************************/
// PSET ASSIGNMENT 2
// //1
// #include <stdio.h>
// #define num_ele(a) (sizeof(a) / sizeof(a[0]))

// int main() {
//     int numbers[] = {2, 3, 4, 5, 6, 7, 8, 9};
//     int arraySize = num_ele(numbers);
//     printf("Size of the array: %d\n", arraySize);

//     return 0;
// }

/***********************************************************************/
// //2
// #include<stdio.h>

// struct point{
//     int x,y;
// }pts;
// void modify(struct point* p, int a,int b){
//     p->x=a;
//     p->y=b;
// }
// int main(){
//     pts.x=10;
//     pts.y=20;
//     printf("Before values are X: %d, Y: %d\n",pts.x,pts.y);
//     modify(&pts,50,60);
//     printf("New Modified values are X: %d, Y: %d\n",pts.x,pts.y);
//     return 0;
// }

/***********************************************************************/
//3
// #include<stdio.h>
// enum type{
//     INT,
//     FLOAT,
//     STRING
// };

// union Data{
//     int i;
//     float f;
//     char* name;
// };

// void printData( enum type t,union Data data ) {
//     switch (t)
//     {
//     case INT:
//         printf("Integer : %d \n", data.i);
//         break;
//     case FLOAT:
//         printf("Float : %.2f \n" , data.f); 
//         break;
//     case STRING:
//         printf("String : %s \n" , data.name);    
//     default:
//         break;
//     }
// }
// int main(){
//     union Data data;
//     data.i=33;
//     printData(INT,data);
//     data.f=3.5;
//     printData(FLOAT,data);
//     data.name="Rahul";
//     printData(STRING,data);
//    return 0;
// }

/*****************************************************************************************/
//4
// #include <stdio.h>
// void square(int n){
//     printf("Square of by pass by value %d is %d\n",n,n*n);
// }
// int Square(int *n){
//     return (*n)*(*n);
// }

// int main() {
//     int n;
//     printf("enter number:");
//     scanf("%d", &n);
//     printf("Original number : %d\n",n);
//     //pass by value
//     square(n);
//     //pass by reference
//     int r=Square(&n);
//     printf("Square of by pass by reference %d is %d\n",n,r);
//     return 0;   
// }

/*****************************************************************************************/
// //5
// #include <stdio.h>
// void printarray(int *arr, int size){
//     for (int i = 0; i < size; i++)
//     {
//         printf("%d ",*arr);
//         arr++;
//     }
//     printf("\n");
// }
// int main(){
//     int array[]={20,30,40,50,60,70};
//     int size=sizeof(array)/sizeof(array[0]);
//     printf("array using pointer: ");
//     printarray(array,size);
//     return 0;
//}
/********************************************************************************/
//6
// #include <stdio.h>
// int main(){
//     //create
//     FILE *file;
//     file=fopen("pset_assign.txt","w");
//     if(file==NULL){
//         perror("Error opening the file.");
//         return 1;
//     }
//     else{
//         for(int i=1;i<=10;i++){
//             fprintf(file,"%d\n",i);
//         }
//     }
//     fclose(file);
//     //read 
//     file=fopen("pset_assign.txt","r");
//     if(file==NULL){
//         perror("Error reading the file.");
//         return 1;
//     }
//     else{
//         int num;
//         while (fscanf(file, "%d", &num) != EOF) {
//         printf("%d\n", num);
//         }
//     }
//     fclose(file);
//     return 0;
// }

/********************************************************************************/
//8
// #include<stdio.h>
// int main(){
//     int n;
//     printf("enter a number: ");
//     scanf("%d",&n);
//     //fizzbuzz
//     for(int i=1;i<=n;i++){
//         if(i%3==0 && i%5==0){
//             printf("FizzBuzz\n");
//         }
//         else if(i%3==0){
//             printf("Fizz\n");
//         }
//         else if(i%5==0){
//             printf("Buzz\n");
//         }
//         else{
//             printf("%d\n",i);
//         }
//     }
//     return 0;
// }

/********************************************************************************/
//7
// #include<stdio.h>

// int main(){
//     int  time,out_temp;
//     double daytime=75.0,nighttime=68.0;
//     double desired;
//     printf("Enter time IN 24 HRS format between (6am to 6pm): ");
//     scanf("%d",&time);
//     printf("enter the outside temperature in(F): ");
//     scanf("%lf",&out_temp);
//     if(time>=6 && time<=18){
//         desired=daytime;
//     }
//     else{
//         desired=nighttime;
//     }

//     double tempdiff=out_temp-desired;
//     if(tempdiff>5){
//         printf("COOLING DOWN\n");
//     }
//     else if(tempdiff< -5){
//         printf("HEATING UP\n");
//     }  
//     else{
//         printf("MAINTANING TEMPRATURE");
//     } 
    
//     return 0;
// }


