#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct student
{
    int rollno;
    char name[30];
    float percentage;
    struct student *next;
}STUD;

STUD *head=NULL;

/* Function Prototypes */

void add_student();
void show_student();
void delete_student();
void modify_student();
void save_file();
void load_file();
void sort_student();
void reverse_list();
void delete_all();
int get_rollno();

/*------------------ MAIN ------------------*/

int main()
{
    char ch;

    load_file();

    while(1)
    {
        printf("\n\n******** STUDENT RECORD MENU ********\n");
        printf("A/a : Add New Record\n");
        printf("D/d : Delete Record\n");
        printf("S/s : Show List\n");
        printf("M/m : Modify Record\n");
        printf("V/v : Save\n");
        printf("T/t : Sort List\n");
        printf("R/r : Reverse List\n");
        printf("L/l : Delete All Records\n");
        printf("E/e : Exit\n");

        printf("\nEnter Choice : ");
        scanf(" %c",&ch);

        switch(ch)
        {
            case 'A':
            case 'a':
                add_student();
                break;

            case 'D':
            case 'd':
                delete_student();
                break;

            case 'S':
            case 's':
                show_student();
                break;

            case 'M':
            case 'm':
                modify_student();
                break;

            case 'V':
            case 'v':
                save_file();
                break;

            case 'T':
            case 't':
                sort_student();
                break;

            case 'R':
            case 'r':
                reverse_list();
                break;

            case 'L':
            case 'l':
                delete_all();
                break;

            case 'E':
            case 'e':
                save_file();
                printf("\nData Saved...\n");
                exit(0);

            default:
                printf("\nInvalid Choice\n");
        }
    }
}

/*---------------- Roll Number Generator ----------------*/

int get_rollno()
{
    int roll=1,found;
    STUD *temp;

    while(1)
    {
        found=0;
        temp=head;

        while(temp)
        {
            if(temp->rollno==roll)
            {
                found=1;
                break;
            }
            temp=temp->next;
        }

        if(found==0)
            return roll;

        roll++;
    }
}

/*---------------- Add Student ----------------*/

void add_student()
{
    STUD *newnode,*temp;

    newnode=(STUD *)malloc(sizeof(STUD));

    newnode->rollno=get_rollno();

    printf("\nAssigned Roll Number : %d\n",newnode->rollno);

    printf("Enter Name : ");
    scanf("%s",newnode->name);

    printf("Enter Percentage : ");
    scanf("%f",&newnode->percentage);

    newnode->next=NULL;

    if(head==NULL)
    {
        head=newnode;
    }
    else
    {
        temp=head;

        while(temp->next)
            temp=temp->next;

        temp->next=newnode;
    }

    printf("\nRecord Added Successfully...\n");
}


/*---------------- Show Students ----------------*/

void show_student()
{
    STUD *temp;

    if(head==NULL)
    {
        printf("\nNo Records Found...\n");
        return;
    }

    temp=head;

    printf("\n-------------------------------------------------\n");
    printf("Roll No\tName\t\tPercentage\n");
    printf("-------------------------------------------------\n");

    while(temp)
    {
        printf("%d\t%-15s%.2f\n",
                temp->rollno,
                temp->name,
                temp->percentage);

        temp=temp->next;
    }

    printf("-------------------------------------------------\n");
}



/*---------------- Delete Student ----------------*/

void delete_student()
{
    STUD *temp,*prev;
    int roll,count=0;
    char name[30],ch;

    if(head==NULL)
    {
        printf("\nNo Records Found...\n");
        return;
    }

    printf("\nDelete By");
    printf("\n1.Roll Number");
    printf("\n2.Name");
    printf("\nEnter Choice : ");
    scanf(" %c",&ch);

    if(ch=='1')
    {
        printf("Enter Roll Number : ");
        scanf("%d",&roll);

        temp=head;
        prev=NULL;

        while(temp)
        {
            if(temp->rollno==roll)
            {
                if(temp==head)
                    head=head->next;
                else
                    prev->next=temp->next;

                free(temp);

                printf("\nRecord Deleted Successfully...\n");
                return;
            }

            prev=temp;
            temp=temp->next;
        }

        printf("\nRoll Number Not Found...\n");
    }
    else if(ch=='2')
    {
        printf("Enter Name : ");
        scanf("%s",name);

        temp=head;

        while(temp)
        {
            if(strcmp(temp->name,name)==0)
            {
                printf("Roll:%d\tName:%s\tPercentage:%.2f\n",
                temp->rollno,temp->name,temp->percentage);
                count++;
            }
            temp=temp->next;
        }

        if(count==0)
        {
            printf("\nName Not Found...\n");
            return;
        }

        printf("\nEnter Roll Number to Delete : ");
        scanf("%d",&roll);

        temp=head;
        prev=NULL;

        while(temp)
        {
            if(temp->rollno==roll)
            {
                if(temp==head)
                    head=head->next;
                else
                    prev->next=temp->next;

                free(temp);

                printf("\nRecord Deleted Successfully...\n");
                return;
            }

            prev=temp;
            temp=temp->next;
        }

        printf("\nInvalid Roll Number...\n");
    }
    else
    {
        printf("\nInvalid Choice...\n");
    }
}


/*---------------- Modify Student ----------------*/

void modify_student()
{
    STUD *temp;
    int roll;
    char name[30],ch;

    if(head==NULL)
    {
        printf("\nNo Records Found...\n");
        return;
    }

    printf("\nModify By");
    printf("\n1.Roll Number");
    printf("\n2.Name");
    printf("\n3.Percentage");
    printf("\nEnter Choice : ");
    scanf(" %c",&ch);

    if(ch=='1')
    {
        printf("Enter Roll Number : ");
        scanf("%d",&roll);

        temp=head;

        while(temp)
        {
            if(temp->rollno==roll)
            {
                printf("Enter New Name : ");
                scanf("%s",temp->name);

                printf("Enter New Percentage : ");
                scanf("%f",&temp->percentage);

                printf("\nRecord Modified Successfully...\n");
                return;
            }
            temp=temp->next;
        }

        printf("\nRoll Number Not Found...\n");
    }
    else if(ch=='2')
    {
        printf("Enter Name : ");
        scanf("%s",name);

        temp=head;

        while(temp)
        {
            if(strcmp(temp->name,name)==0)
            {
                printf("Roll:%d  Name:%s  Percentage:%.2f\n",
                temp->rollno,temp->name,temp->percentage);
            }
            temp=temp->next;
        }

        printf("\nEnter Roll Number to Modify : ");
        scanf("%d",&roll);

        temp=head;

        while(temp)
        {
            if(temp->rollno==roll)
            {
                printf("Enter New Name : ");
                scanf("%s",temp->name);

                printf("Enter New Percentage : ");
                scanf("%f",&temp->percentage);

                printf("\nRecord Modified Successfully...\n");
                return;
            }

            temp=temp->next;
        }

        printf("\nRoll Number Not Found...\n");
    }
    else if(ch=='3')
    {
        float per;

        printf("Enter Percentage : ");
        scanf("%f",&per);

        temp=head;

        while(temp)
        {
            if(temp->percentage==per)
            {
                printf("Roll:%d  Name:%s  Percentage:%.2f\n",
                temp->rollno,temp->name,temp->percentage);
            }
            temp=temp->next;
        }

        printf("\nEnter Roll Number to Modify : ");
        scanf("%d",&roll);

        temp=head;

        while(temp)
        {
            if(temp->rollno==roll)
            {
                printf("Enter New Name : ");
                scanf("%s",temp->name);

                printf("Enter New Percentage : ");
                scanf("%f",&temp->percentage);

                printf("\nRecord Modified Successfully...\n");
                return;
            }

            temp=temp->next;
        }

        printf("\nRoll Number Not Found...\n");
    }
    else
    {
        printf("\nInvalid Choice...\n");
    }
}


/*---------------- Save File ----------------*/

void save_file()
{
    FILE *fp;
    STUD *temp;

    fp = fopen("student.dat","wb");

    if(fp == NULL)
    {
        printf("\nUnable to Open File...\n");
        return;
    }

    temp = head;

    while(temp)
    {
        fwrite(temp,sizeof(STUD),1,fp);
        temp = temp->next;
    }

    fclose(fp);

    printf("\nRecords Saved Successfully...\n");
}


/*---------------- Load File ----------------*/

void load_file()
{
    FILE *fp;
    STUD *newnode,*temp;

    fp = fopen("student.dat","rb");

    if(fp == NULL)
        return;

    while(1)
    {
        newnode = (STUD *)malloc(sizeof(STUD));

        if(fread(newnode,sizeof(STUD),1,fp)!=1)
        {
            free(newnode);
            break;
        }

        newnode->next = NULL;

        if(head == NULL)
        {
            head = newnode;
        }
        else
        {
            temp = head;

            while(temp->next)
                temp = temp->next;

            temp->next = newnode;
        }
    }

    fclose(fp);
}

/*---------------- Sort Student ----------------*/

void sort_student()
{
    STUD *p1,*p2;
    int choice;

    int roll;
    char name[30];
    float per;

    if(head==NULL || head->next==NULL)
    {
        printf("\nNot Enough Records...\n");
        return;
    }

    printf("\nSort By");
    printf("\n1.Name");
    printf("\n2.Percentage");
    printf("\nEnter Choice : ");
    scanf("%d",&choice);

    if(choice==1)
    {
        for(p1=head;p1!=NULL;p1=p1->next)
        {
            for(p2=p1->next;p2!=NULL;p2=p2->next)
            {
                if(strcmp(p1->name,p2->name)>0)
                {
                    roll=p1->rollno;
                    p1->rollno=p2->rollno;
                    p2->rollno=roll;

                    strcpy(name,p1->name);
                    strcpy(p1->name,p2->name);
                    strcpy(p2->name,name);

                    per=p1->percentage;
                    p1->percentage=p2->percentage;
                    p2->percentage=per;
                }
            }
        }

        printf("\nSorted By Name Successfully...\n");
    }
    else if(choice==2)
    {
        for(p1=head;p1!=NULL;p1=p1->next)
        {
            for(p2=p1->next;p2!=NULL;p2=p2->next)
            {
                if(p1->percentage>p2->percentage)
                {
                    roll=p1->rollno;
                    p1->rollno=p2->rollno;
                    p2->rollno=roll;

                    strcpy(name,p1->name);
                    strcpy(p1->name,p2->name);
                    strcpy(p2->name,name);

                    per=p1->percentage;
                    p1->percentage=p2->percentage;
                    p2->percentage=per;
                }
            }
        }

        printf("\nSorted By Percentage Successfully...\n");
    }
    else
    {
        printf("\nInvalid Choice...\n");
    }
}


/*---------------- Reverse List ----------------*/

void reverse_list()
{
    STUD *prev=NULL,*curr=head,*next;

    if(head==NULL)
    {
        printf("\nNo Records Found...\n");
        return;
    }

    while(curr)
    {
        next=curr->next;
        curr->next=prev;
        prev=curr;
        curr=next;
    }

    head=prev;

    printf("\nList Reversed Successfully...\n");
}


/*---------------- Delete All ----------------*/

void delete_all()
{
    STUD *temp;

    if(head==NULL)
    {
        printf("\nNo Records Found...\n");
        return;
    }

    while(head)
    {
        temp=head;
        head=head->next;
        free(temp);
    }

    printf("\nAll Records Deleted Successfully...\n");
}


















