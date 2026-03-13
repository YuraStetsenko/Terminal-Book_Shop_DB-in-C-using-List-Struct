#define Books 1500
#define RLen 150
#define _CRT_SECURE_NO_WARNINGS
#define CONDITION pages < 400
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct books
{
	char author[40];
	char book[40];
	int year;
	int pages;
	double price;
	struct books *next;
}book;
typedef struct processing
{
	book* current;
	book* first;
}info;


void getfile(FILE*, char[]);
book* getbooksio(const char[], book*, char, const char[]);
void authorio(info*, char*, char);
void bookio(info*, char*, char);
void yeario(info*, char*, char);
void pagesio(info*, char*, char);
void priceio(info*, char*, char);
int maxprice(book*);
void pr_ahead(book*, char* [], int);
void pr_bhead(book*, char* [], int);
void pr_yhead(book*, char* [], int);
void pr_nhead(book*, char* [], int);
void pr_phead(book*, char* [], int);
void sort_by_lastnames(book*, char);
int* getlastnames(book*, int);
void cleanstrs(book*, book*);
book* new_elements(book*, char);
book* cond_delete(book*);
void freelist(book*);