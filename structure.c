/*
    asks how many books they want to enter initially, takes details of each book as input and
    displays the details of each book 
*/ 
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
struct record
{
    /*char title[50];
    char author[50];
    char publisher[50];
    */
    char *title;
    char *author;
    char *publisher;
    int id;
    int quantity;
    int issued;
};

/*int currentbooks(struct record *book)
    {
        return sizeof(book)/sizeof(struct record);
    } this is wrong! WHY??? 
    well, book is a pointer variable and operand sizeof when used on a pointer variable will
    give 8 bytes i.e. the size of the pointer varibale
    so u cant use sizeof(book)/sizeof(struct record) to calculate the current no of books
*/ 
// function to store any legnth of string using dynamic memory allocation
char *getname(char prompt[])
{
    char *temp;
    int size=10;
    int i=0;
    char ch;
    temp=(char *)calloc(size,sizeof(char));
    while(i==0)
    {
    printf("%s",prompt);
    while((ch=getchar())!='\n')
    {
        if(size-i==1)
        {
            size=size*2;
            char *cptr=realloc(temp,size*sizeof(char));
            if(cptr==NULL){printf("memory allocation failed\n"); return NULL;}
            temp=cptr;
        }
        temp[i]=ch;
        i++;
    } if(i==0){printf("invalid input, try again\n");}
    }   
        temp[i]='\0';
        return temp;
}
//function to take input book details
void inputBookDetails(int startingIndex,int endingIndex, struct record *book){
    printf("input all the book details\n");
    for (int i = startingIndex; i < endingIndex; i++)
    {
        /*printf("enter book title: ");
        fgets(book[i].title,50,stdin);
        book[i].title[strcspn(book[i].title,"\n")]='\0';
        printf("enter book author: ");
        fgets(book[i].author,50,stdin);
        book[i].author[strcspn(book[i].author,"\n")]='\0';
        printf("enter book publsiher: ");
        fgets(book[i].publisher,50,stdin);
        book[i].publisher[strcspn(book[i].publisher,"\n")]='\0';
        */
        book[i].title = getname("Enter book title: ");
        book[i].author = getname("Enter author name: ");
        book[i].publisher = getname("Enter publisher name: ");
        printf("enter book id and quantity: ");
        scanf("%d %d",&book[i].id,&book[i].quantity);
        getchar();
    }


}



//function to display the books
    void display(struct record *book,int capacity)
    {
        /*printf("BOOK TITLE  \t\tID  AUTHOR  \t\tPUBLISHER   \tQUANTITY  ISSUED\n");
        for (int i = 0; i < current_no_books; i++)
        {
            printf("%-12s\t%-4d%-12s%-12s%-10d%-4d\n",book[i].title,book[i].id,
            book[i].author,book[i].publisher,book[i].quantity,book[i].issued);
        }*/
       printf("%-25s %-8s %-20s %-20s %-12s %-8s\n",
       "BOOK TITLE", "ID", "AUTHOR", "PUBLISHER", "QUANTITY", "ISSUED");

        printf("-------------------------------------------------------------------------------------------------\n");

        for (int i = 0; i < capacity; i++)
        { //if(strcmp(book[i].title,"")!=0)
            if(book[i].title!=NULL)
        {
           printf("%-25s %-8d %-20s %-20s %-12d %-8d\n",
           book[i].title,
           book[i].id,
           book[i].author,
           book[i].publisher,
           book[i].quantity,
           book[i].issued);
        }
        }
    }   
// function to find current no of books
int currentNoBooks(struct record *book, int capacity){
        int current_no_books=0;
        for (int i = 0; i < capacity; i++)
        {   
            if(book[i].title!=NULL){current_no_books++;}
            //if(strcmp(book[i].title,"")!=0){current_no_books++;}
        }
        return current_no_books;
        
}

// adding new books,THIS ONLY WORKS IF INITIALLY THE USER ENTERED SM BOOKS AND THE REST WERE LEFT BLANK
void addbooks(struct record **book_ptr,int *capacity,int *current_no_books)
{   
    int additional;
    printf("how many books do u want to add? ");
    scanf("%d",&additional);
    getchar();
    int diff = *capacity - *current_no_books;
    
    if(diff<additional)
    {
        struct record *temp;
        temp=realloc(*book_ptr,(*capacity+additional-diff)*sizeof(struct record));
        if(temp==NULL){printf("memory allocation failed\n"); return;}

        int old_capacity=*capacity;
        for (int i = old_capacity; i < *current_no_books+additional; i++)
        {
            temp[i]=(struct record){0};
        }
        
        *capacity=*capacity+additional-diff;
        *book_ptr=temp;
        inputBookDetails(*current_no_books,*capacity,*book_ptr);
    }
    else
    {

        inputBookDetails(*current_no_books,*current_no_books+additional,*book_ptr);
    }
    *current_no_books=currentNoBooks(*book_ptr,*capacity);
}

// function to sort books by id 
void sortByID(struct record *book,int current_no_books)
{
    int n=current_no_books;
    for (int i = 0; i < n-1; i++)
    {
        for (int j = 0; j < n-1-i; j++)
        {
            if(book[j].id>book[j+1].id)
            {
                struct record temp;
                temp=book[j];
                book[j]=book[j+1];
                book[j+1]=temp;
            }
        }
        
    }
    
}

// fucntion for binary search by id
int binaryID(struct record *book,int current_no_books,int keyId)
{
    //sortByID(book,current_no_books);
    int low=0;
    int high=current_no_books-1;
    while(low<=high)
    {
        int mid=(low+high)/2;
        if(keyId==book[mid].id){return mid;}
        else if(keyId>book[mid].id){low=mid+1;}
        else if(keyId<book[mid].id){high=mid-1;}
    } return -1;
}

//function to search for books by id
void searchById(struct record *book,int current_no_books)
{
    int keyId;
    printf("enter book id for search: ");
    scanf("%d",&keyId);
    getchar();
    sortByID(book,current_no_books);
    int index=binaryID(book,current_no_books,keyId);
    if(index!=-1)
    {
        printf("the book u were looking for was found\n");
        printf("%-25s %-8s %-20s %-20s %-12s %-8s\n",
       "BOOK TITLE", "ID", "AUTHOR", "PUBLISHER", "QUANTITY", "ISSUED");
        printf("-------------------------------------------------------------------------------------------------\n");
        printf("%-25s %-8d %-20s %-20s %-12d %-8d\n",
           book[index].title,
           book[index].id,
           book[index].author,
           book[index].publisher,
           book[index].quantity,
           book[index].issued);
    }
    else{printf("book not found\n");}
    }

void searchByauthor(struct record *book,int current_no_books)
{
    char *search_author = getname("enter the author name you are looking for: ");
    struct record ** matches;
    matches=(struct record **)calloc(current_no_books,sizeof(struct record *));
    int j=0;
    for (int i = 0; i < current_no_books; i++)
    {
        if(strcmp(book[i].author,search_author)==0)
        {
            matches[j]=&book[i];
            j++;
        }
    }
    int total_matches=j;
    if(j==0){print("no matches found\n");       return;}
    else
    {
        printf("total no of books by the author is %d\n",total_matches);
         printf("%-25s %-8s %-20s %-20s %-12s %-8s\n",
       "BOOK TITLE", "ID", "AUTHOR", "PUBLISHER", "QUANTITY", "ISSUED");
        printf("-------------------------------------------------------------------------------------------------\n");
        for(int i=0;i<total_matches;i++)
        {
           printf("%-25s %-8d %-20s %-20s %-12d %-8d\n",
           matches[i]->title,
           matches[i]->id,
           matches[i]->author,
           matches[i]->publisher,
           matches[i]->quantity,
           matches[i]->issued);
        }
}



int main()
{   
    printf("WELCOME TO LIBRARY MANAGEMENT SYSTEM\n");
    int initial_no_books;
    int current_no_books=0;
    int capacity=0;
    struct record *book;
    printf("how many books do u want to enter initially? ");
    scanf("%d",&initial_no_books);
    getchar();
    book = (struct record*)calloc(initial_no_books,sizeof(struct record));
    if(book==NULL){printf("memory allocation failed\n"); return 1;}
    inputBookDetails(0,initial_no_books,book);
    /*printf("input book details\n");
    for (int i = 0; i < initial_no_books; i++)
    {
        printf("enter book title: ");
        fgets(book[i].title,50,stdin);
        book[i].title[strcspn(book[i].title,"\n")]='\0';
        printf("enter book author: ");
        fgets(book[i].author,50,stdin);
        book[i].author[strcspn(book[i].author,"\n")]='\0';
        printf("enter book publsiher: ");
        fgets(book[i].publisher,50,stdin);
        book[i].publisher[strcspn(book[i].publisher,"\n")]='\0';
        printf("enter book id and quantity: ");
        scanf("%d %d",&book[i].id,&book[i].quantity);
        getchar();
    }*/
    capacity=initial_no_books;
    current_no_books=currentNoBooks(book,capacity);

    /*display(book,capacity);
    printf("do u want to add books(1/0): ");
    scanf("%d",&response);
    getchar();
    if(response==1){addbooks(&book,&capacity,&current_no_books);
    display(book,capacity);}
    else{printf("okay\n");}
    */

    int choice;
    do
    {   printf("-------------------------------------------------------------------------\n");
        printf("\n1.Display all books\n");
        printf("\n2.Add books\n");
        printf("\n3.Search book by id\n");
        printf("\n4.View current no of books\n");
        printf("\n5.Exit\n");
        printf("enter choice: ");
        scanf("%d",&choice);
        getchar();
        switch (choice)
        {
            case 1: display(book,capacity);
            break;
            case 2: addbooks(&book,&capacity,&current_no_books);
            break;
            case 3: searchById(book,current_no_books);
            break;
            case 4: printf("the current no of books is %d\n",currentNoBooks(book,capacity));
            break;
            case 5: printf("exiting library system\n");
                    break;

            default: printf("invalid input, try again\n");
            
            
        }
    } while (choice!=5);
    
    printf("thank you\n");
    free(book);
    for (int i = 0; i < capacity; i++)
    {
        free(book[i].title);
        free(book[i].author);
        free(book[i].publisher);
    }
    
}
