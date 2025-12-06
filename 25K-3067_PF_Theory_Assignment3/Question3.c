
#include <stdio.h>
#include <string.h> 

typedef struct employee{
    int id;
    char name[50];
    char designation[30];
    float salary;
}Employee;
void displayEmployees(Employee *arr, int size);
void findHighestSalary(Employee *arr, int size);
Employee searchbyid(Employee *arr, int size, int searchid);
Employee searchbyname(Employee *arr, int size, char *searchname);
void bonus(Employee *arr, int size);

int main(){
    int n=0;
    printf("Enter number of employees:\n");
    scanf("%d", &n);
    getchar();
    Employee emp[n];
    int i=0;
    for (i; i<n; i++){
        printf("Enter Employee %d ID:\n", i+1);
        scanf("%d", &emp[i].id);
        getchar();
        printf("Enter Employee %d Name:\n", i+1);
        fgets(emp[i].name, 50, stdin);
        emp[i].name[strcspn(emp[i].name, "\n")]= '\0';
        printf("Enter Employee %d Designation:\n", i+1);
        fgets(emp[i].designation, 30, stdin);
        emp[i].designation[strcspn(emp[i].designation, "\n")]= '\0';
        printf("Enter Employee %d Salary:\n", i+1);
        scanf("%f", &emp[i].salary);
    }
    int choice=0;
    do {
    	printf("What would you like to do?\n1.Display All Employees\n2.Display Highest Salary Employee\n3.Search By ID\n4.Search by Name\n5.Give bonus\n6.Exit");
    	scanf("%d", &choice);
    	getchar();
    	if (choice==1){
    		displayEmployees(emp, n);
		}else if (choice==2){
			findHighestSalary(emp, n);
		}else if (choice==3){
			int searchid=0;
			Employee tempemp;
			printf("Enter searchID:\n");
			scanf("%d", &searchid);
			getchar();
			tempemp= searchbyid(emp, n, searchid);
			printf("%d\t\t%s\t\t%s\t\t%.2f\n", tempemp.id, tempemp.name, tempemp.designation, tempemp.salary);
		}else if(choice==4){
			char searchname[50];
			Employee tempempn;
			printf("Enter seach name:\n");
			fgets(searchname, 50, stdin);
			searchname[strcspn(searchname, "\n")]= '\0';
			tempempn=searchbyname(emp, n, searchname);
			printf("%d\t\t%s\t\t%s\t\t%.2f\n", tempempn.id, tempempn.name, tempempn.designation, tempempn.salary);
			
		}else if(choice==5){
			bonus(emp, n);
		}
	}while(choice!=6);
	    
    return 0;
}

void displayEmployees(Employee *arr, int size){
	printf("ID\t\tName\t\t\tDesignation\t\tSalary\n\n");
	int i=0;
	for (i; i<size; i++){
		printf("%d\t\t%s\t\t%s\t\t%.2f\n", arr[i].id, arr[i].name, arr[i].designation, arr[i].salary);
	}
}

void findHighestSalary(Employee *arr, int size){
	int maxind=0;
	int i=0;
	for (i; i<size; i++){
		if (arr[i].salary>arr[maxind].salary){
			maxind= i;
		}
	}
	printf("Highest Salary:\n");
	printf("ID\t\tName\t\t\tDesignation\t\tSalary\n\n");
	printf("%d\t\t%s\t\t%s\t\t%.2f\n", arr[maxind].id, arr[maxind].name, arr[maxind].designation, arr[maxind].salary);	
}

Employee searchbyid(Employee *arr, int size, int searchid){
	int i=0;
	for (i; i<size; i++){
		if (arr[i].id==searchid){
			return arr[i];
		}
	}
}

Employee searchbyname(Employee *arr, int size, char *searchname){
	int i=0;
	for (i; i<size; i++){
		if (strcmp(arr[i].name, searchname)==0){
			return arr[i];
		}
	}
	
}

void bonus(Employee *arr, int size){
	int i=0;
	for (i; i<size; i++){
		if (arr[i].salary<50000){
			arr[i].salary+=(arr[i].salary*0.1);
		}
	}
}
