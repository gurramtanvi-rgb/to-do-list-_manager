#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct node{
    int id;
    char task[100];
    int completed;
    struct node*next;
};

struct node*head=NULL;
struct node*temp=NULL;
struct node*prev=NULL;
struct node*newnode;
int i=0;

void add_task(){
    newnode = (struct node*)malloc(sizeof(struct node));
    i=i+1;
    newnode->id=i;
    newnode->completed=0;
    printf("Enter the task %d:",i);
    getchar();
    fgets(newnode->task,sizeof(newnode->task),stdin);
    newnode->task[strcspn(newnode->task, "\n")] = 0;
    

    if(head==NULL){
       head = newnode;
       newnode->next=NULL;
    }
    else{
       temp=head;
       while(temp->next!=NULL){
           temp=temp->next;
       }
       temp->next=newnode;
       newnode->next=NULL;
    }
}

void view_tasks(){
    temp=head;

    if(temp==NULL){
        printf("No tasks yet!");
        return;
    }
    
    printf("----------------------------------------------------------------\n");
    printf("%-5s %-20s %-10s\n","ID","Task Description","Status");
    printf("----------------------------------------------------------------\n");

    while(temp!=NULL){
    printf("%-5d %-20s ",temp->id,temp->task);

        if(temp->completed == 1){
            printf("%-10s\n","Completed");
        }
        else{
            printf("%-10s\n","Pending");
        }
        temp=temp->next;
    }
    printf("\n");

}

void mark_status(){
    temp=head;
    int r;
    printf("Enter the id of the task to mark completed:");
    scanf("%d",&r);

    for(int i=1;i<=r-1;i++){
        temp=temp->next;
    }
    temp->completed = 1;

    printf("\nTask Updated Successfully!\n\n");
}

void delete_task(){
    temp=head;
    int r;
    printf("Enter the id of the task to delete:");
    scanf("%d",&r);

    if(head==NULL){
        printf("No tasks yet!");
        return;
    }
    else if(r == 1){
        temp=head;
        head=head->next;
        free(temp);
        return;
    }
    else{
        for(int i=1;i<r;i++){
            prev=temp;
            temp=temp->next;
    }
      prev->next=temp->next;
      free(temp);
    }
    
    int i=1;
    temp=head;
    while(temp!=NULL){
        temp->id=i;
        i++;
        temp=temp->next;
    }
    printf("\nTask deleted Successfully!\n\n");

}


int main(){
    do{
        int n;
      printf("\n-------------TO-DO-LIST------------\n");
      printf("1.Add task\n2.View tasks\n3.Mark Completed\n4.Delete task\n");
      printf("------------------------------------\n");

      printf("\nEnter a Choice:");
      scanf("%d",&n);

      switch(n){
        case 1:add_task();break;
        case 2:view_tasks();break;
        case 3:mark_status();break;
        case 4:delete_task();break;
        default:return 0;
      }
    }while(1);

}