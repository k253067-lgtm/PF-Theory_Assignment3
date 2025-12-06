#include <stdio.h>
#include <string.h>
int updateslot=-1;
typedef struct book{
	int id;
	int score;
	int count;
}Book;
void add(Book *arr, int size,int x, int y);

int main(){
	int capacity, Q;
	scanf("%d %d", &capacity, &Q);
	Book shelf[capacity];
	int i=0;
	for (i; i<capacity; i++){
		shelf[i].id=-1;
		shelf[i].score=0;
		shelf[i].count=0;
	}
	i=0; 
	for (i; i<Q; i++){
		
		char op[7];
		scanf("%s", op);
		if (strcmp(op, "ADD")==0){
			int x=0, y=0;
			scanf("%d %d", &x, &y);
			add(shelf, capacity, x, y);
		}else if (strcmp(op, "ACCESS")==0){
			int x=0;
			scanf("%d", &x);
			printf("%d\n",access(shelf, capacity, x));
		}
	}
	
	
	return 0;
}
void add(Book *arr, int size,int x, int y){
	int i=0;
	for (i; i<size; i++){
		if (arr[i].id==-1){
			updateslot=i;
		}
	}
	if (updateslot==-1){
		int minscoreind=0;
		i=0;
		for (i; i<size; i++){
			if (arr[i].score<arr[minscoreind].score){
				minscoreind= i;
			}
		}
		updateslot=minscoreind;
	}
	
	arr[updateslot].id= x;
	arr[updateslot].score=y;
	updateslot=-1;
}
int access(Book *arr, int size, int x){
	int found=-1;
	int i=0;
	for (i; i<size; i++){
		if (arr[i].id==x){
			found=i;
		}
	}
	if (found==-1){
		return -1;
	}else{
		return arr[found].score;
	}
	
	
}

