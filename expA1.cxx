#include<stdio.h>
#include<stdlib.h>
struct book{
    int id;
    char tital[30];
    char author[30];
    float price;
    int status;
};
struct book*b;
int i,n;
void creat(){
    printf("\n Enter number of Books:");
    scanf("%d",&n);
    b=(struct book*)malloc(n*sizeof(struct book));
    for(int i=0; i<n; i++){
        printf("\nBook id:");
        scanf("%d",&b[i].id);
        printf("\n Tital:");
        scanf("%s[^\n]",&b[i].tital);
        printf("\n Author:");
        scanf("%s[^\n]",&b[i].author);
        printf("\n Price: ");
        scanf("%f",&b[i].price);
        b[i].status=i;
    }
}
void display(){
    int id;
    printf("enter book id :");
    scanf("%d",&id);
    for(i=0; i<n; i++){
        printf("\n Book Id is : %d",b[i].id);
        printf("\n Tital %s: ",b[i].tital);
        printf("\n Author %s:",b[i].author);
        printf("\n price:%2f",b[i].price);
        if(b[i].status==1)
            printf("\nStatus : Book is avilable :");
        else
            printf("\nStatus:Book is not avilable");
    }
}
void searchBook(){
    int id,i;
    printf("\nEnter Book id :");
    scanf("%d",&id);
    for(int i=0; i<n; i++){
        if(b[i].id==id){
           printf("\nBook id:%d",b[i].id);
            printf("\ntital:%s",b[i].tital);
            printf("\nauthor:%s",b[i].author);
            printf("\nprice : %2f",b[i].price);
            return;
        }
    }
    printf("\nBook is not avilable :");
}
void issueBook(){
    int id,i;
    printf("\nenter book id :");
    scanf("%d",&id);
    if(b[i].id==id){
        if(b[i].status==1){
            b[i].status==0;
            printf("\nBook issued sucessfully:");
        }
    else{
        printf("\nBook is alredy issued");
    }
  }
    printf("\nbook is not found");
}
void returnBook(){
    int id,i;
    printf("\nenter Book id:");
    scanf("%d",&id);
    if(b[i].id==id){
        if(b[i].status==0){
            b[i].status==1;
            printf("\nBook returns sucessfully");
        }
        else{
            printf("\nBook were alredy returned");
        }
    }
    printf("\nBook is not found");
}
int main() {
    int ch;
    do{
        printf("\n1 Add Book Detailes:");
        printf("\n2 Display Book Detailes:");
        printf("\n3 Search Book by Book id:");
        printf("\n4 isueeBook");
        printf("\n5 return Book");
        printf("\n6 exit:");
        printf("\nEnter Your choice:");
        scanf("%d",&ch);
        switch(ch){
            case 1:
            creat();
            break;
            case 2:
            display();
            break;
            case 3:
            searchBook();
            break;
            case 4:
            issueBook();
            break;
            case 5:
            returnBook();
            case 6:
            printf("program is ended !!");
            break;
            default:
            printf("\ninvalid choice :");
        }
    }while(ch!=0);
        return 0;

}
