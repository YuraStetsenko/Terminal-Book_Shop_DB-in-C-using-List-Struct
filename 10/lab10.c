#include "lab10.h"
#include <ctype.h>

void getfile(FILE* input, char str[])
{
	char a = 0;
	int i = 0;
	a = fgetc(input);
	for (; a != EOF; i++)
	{
		str[i] = a;
		a = fgetc(input);
	}
	if (str[i] != '\n')
	{
		str[i + 1] = '\n';
		str[i + 2] = '\0';
	}
	else str[i + 1] = '\0';
}

void authorio(info *list, char* plex, char c)
{
	if (c == 'i' || c == 's' || c == 'g' || c == 'r')
		strcpy(list->current->author, plex);
	else if (c == 'o' || c == 'p' || c == 'w' || c == 't')
		printf("%s   ", list->current->author);
	else fprintf(stderr, "Error. The order argument is invalid.");
}

void bookio(info *list, char* plex, char c)
{
	if (c == 'i' || c == 's' || c == 'g' || c == 'r')
		strcpy(list->current->book, plex);
	else if (c == 'o' || c == 'p' || c == 'w' || c == 't')
		printf("%s   ", list->current->book);
	else fprintf(stderr, "Error. The order argument is invalid.");
}

void yeario(info* list, char* plex, char c)
{
	if (c == 'i' || c == 's' || c == 'g' || c == 'r')
		list->current->year = atoi(plex);
	else if (c == 'o' || c == 'p' || c == 'w' || c == 't')
	{
		printf("%d;   ", list->current->year);
		int ctr = 0;
		for (int j = list->current->year; j > 9; j /= 10, ctr++);
		for (ctr = 15 - ctr; ctr; ctr--, printf(" "));
	}
	else fprintf(stderr, "Error. The order argument is invalid.");
}

void pagesio(info* list, char* plex, char c)
{
	if (c == 'i' || c == 's' || c == 'g' || c == 'r')
		list->current->pages = atoi(plex);
	else if (c == 'o' || c == 'p' || c == 'w' || c == 't')
	{
		printf("%d;   ", list->current->pages);
		int ctr = 0;
		for (int j = list->current->pages; j > 9; j /= 10, ctr++);
		for (ctr = 14 - ctr; ctr; ctr--, printf(" "));
	}
	else fprintf(stderr, "Error. The order argument is invalid.");
}

void priceio(info* list, char* plex, char c)
{
	if (c == 'i' || c == 's' || c == 'g' || c == 'r')
		list->current->price = atof(plex);
	else if (c == 'o' || c == 'p' || c == 'w' || c == 't')
	{
		printf("%.2f;   ", list->current->price);
		int ctr = 0;
		for (int j = (int)list->current->price; j > 9; ctr++)
			j /= 10;
		for (int k = 0, ct = maxprice(list->first) - ++ctr; k < ct; k++)
			printf(" ");
	}
	else fprintf(stderr, "Error. The order argument is invalid.");
}

int maxprice(book *first)
{
	int maxpr = (int)first->price;
	book *current = first->next;
	while(current != NULL)
	{
		if (current->price > maxpr)
			maxpr = (int)current->price;
		current = current->next;
	}
	int ctr = 1;
	for (; maxpr > 9; ctr++)
		maxpr /= 10;
	return ctr;
}

void pr_ahead(book* first, char* heads[], int i)
{
	printf("%s;   ", heads[i]);
	int amaxlen = 6;
	book *current = first;
	while (current != NULL)
	{
		if (strlen(current->author) > amaxlen)
			amaxlen = strlen(current->author);
		current = current->next;
	}
	for (int k = 0, ct = amaxlen - 7; k < ct; k++)
		printf(" ");
}
void pr_bhead(book* first, char* heads[], int i)
{
	printf("%s;   ", heads[i]);
	int bmaxlen = 11;
	book *current = first;
	while (current != NULL)
	{
		if (strlen(current->book) > bmaxlen)
			bmaxlen = strlen(current->book);
		current = current->next;
	}
	for (int k = 0, ct = bmaxlen - 12; k < ct; k++)
		printf(" ");
}
void pr_yhead(book* first, char* heads[], int i)
{
	printf("%s;   ", heads[i]);
}
void pr_nhead(book* first, char* heads[], int i)
{
	printf("%s;   ", heads[i]);
}
void pr_phead(book* first, char* heads[], int i)
{
	printf("%s;   ", heads[i]);
	for (int k = 0, ct = maxprice(first) - 2; k < ct; k++)
		printf(" ");
}


book* getbooksio(const char str[], book *first, char c, const char order[])
{
	char headstr[RLen] = { 0 }, buffstr[RLen * Books]; strcpy(buffstr, str);
	char* plex = NULL;
	char checkorder[5] = { 'a', 'b', 'y', 'n', 'p' };
	char* checktype[5] = { "Author", "Book's Name", "Publication Year", "Number of Pages", "Price" }; //Масив із можливими заголовками
	void (*pcheckio[5])(info*, char*, char) = {authorio, bookio, yeario, pagesio, priceio};
	//Масив з вказ. на функц. в порядку масиву заголовків
	void (*pio[50])(info*, char*, char); //Масив, куди вказ. на функц. запишуться в правильному порядку
	
	if (c == 'i' || c == 's' || c == 'g' || c == 'r' || ((c == 'o' || c == 'p' || c == 'w' || c == 't') && strstr(order, "G")))
	{
		plex = strtok(buffstr, ";");
		strcat_s(headstr, RLen, plex);
		strcat_s(headstr, RLen, ";");
		for (int j = 0; j < 5; j++)
			if (strstr(plex, checktype[j]))
			{
				pio[0] = pcheckio[j]; break;
			}
		strcat_s(headstr, RLen, plex);
		strcat_s(headstr, RLen, ";");


		for (int i = 1; i < 5; i++)
		{
			plex = strtok(NULL, ";");
			for (int j = 0; j < 5; j++)
				if (strstr(plex, checktype[j]))
				{
					pio[i] = pcheckio[j]; break;
				}
			strcat_s(headstr, RLen, plex);
			strcat_s(headstr, RLen, ";");
		}
	}
	if (c == 'i' || c == 's' || c == 'g' || c == 'r')
	{
		info list; list.first = (book*)malloc(sizeof(book)); 
		book* prev = list.first;
		list.current = list.first;
		list.current->next = NULL;
		for (int j = 0; j < 5; j++)
		{
			plex = strtok(NULL, ";");
			if (plex == NULL)
				{free(list.current); list.current = NULL; break;}
			(*pio[j])(&list, plex, c);
		}
		while(plex != NULL)
		{
			list.current->next = (book*)malloc(sizeof(book));
			list.current = list.current->next;
			list.current->next = NULL;
			for (int j = 0; j < 5; j++)
			{
				plex = strtok(NULL, ";");
				if (plex == NULL)
					{free(list.current); prev->next=NULL; break;}
				(*pio[j])(&list, plex, c);
			}
			prev = list.current;
		}
		cleanstrs(list.first, list.first); //видалення пробілів та табуляцій перед стрічками та додання відповідної кількості табуляцій в кінець стрічок
		return list.first;
	}
	else if (c == 'o' || c == 'p' || c == 'w' || c == 't')
	{
		FILE* out = fopen("out.txt", "w");
		if (out == NULL)
			printf("Couldn't create a file to write down the list");
		book* helplist = NULL;
		info list = { first, first };
		int condition = 1, ordlen = strlen(order);
		for (int i = 0; i < ordlen; i++)
			if (order[i] == 'G')
				{condition--; break; }
		if (condition)
		{
			void (*pheadcheck[5])(book*, char* [], int) = { pr_ahead,pr_bhead,pr_yhead,pr_nhead,pr_phead };
			void (*ppr_head[50])(book*, char* [], int);
			char *pheads[50];
			for (int i = 0; i < ordlen; i++)
				for (int j = 0; j < 5; j++)
					if (order[i] == checkorder[j])
					{
						pio[i] = pcheckio[j];
						ppr_head[i] = pheadcheck[j];
						pheads[i] = checktype[j];
						break;
					}
			printf("\n");
			for (int i = 0; i < ordlen; i++)
				(*ppr_head[i])(first, pheads, i);
			printf("\n");
			for (int i = 0; list.current != NULL ; i++)
			{
				for (int j = 0; j < ordlen; j++)
					(*pio[j])(&list, "anything", c);
				list.current = list.current->next;
				printf("\n");
			}
		}
		else
		{
			void (*pheadcheck[5])(book*, char* [], int) = { pr_ahead,pr_bhead,pr_yhead,pr_nhead,pr_phead };
			void (*ppr_head[50])(book*, char* [], int);
			char* pheads[50];
			plex = strtok(headstr, ";");
			for (int i = 0; i < 5; i++)
			{
				plex = strtok(NULL, ";");
				for (int j = 0; j < 5; j++)
					if (strstr(plex, checktype[j]))
					{
						pio[i] = pcheckio[j];
						ppr_head[i] = pheadcheck[j];
						pheads[i] = checktype[j];
						break;
					}
			}
			printf("\n");
			for (int i = 0; i < 5; i++)
				(*ppr_head[i])(first, pheads, i);
			printf("\n");
			for (int i = 0; list.current != NULL; i++)
			{
				for (int j = 0; j < 5; j++)
					(*pio[j])(&list, "anything", c);
				printf("\n");
				list.current = list.current->next;
			}
		}
		fclose(out);
	}
	else fprintf(stderr, "Error. The order argument is invalid.");
	return NULL;
}

int* getlastnames(book* first, int n)
{
	int* ADDlist = (int*)calloc(n, sizeof(int));
	book *current = first;

	for (int i = 0; current != NULL ; i++)
	{
		char buffer[Books*RLen];
		char* pbuff;
		strcpy(buffer, current->author);
		pbuff = buffer;
		for (char* plex = strtok(buffer, " "); plex != NULL; plex = strtok(NULL, " "))
			pbuff = plex;
		ADDlist[i] = pbuff - buffer;
		current = current->next;
	}
	return ADDlist;
}

void sort_by_lastnames(book* first, char c)
{
	int n = 0;
	book* current = first;
	for (; current != NULL; n++) 
		current = current->next;
	int* ADDlist = getlastnames(first, n);
	if (c == 'b')
		for (int i = 0; i != n - 1;)
		{
			i = 0;
			current = first;
			for (int j = 0; j < n - 1; j++)
			{
				for (int r = 0; (r < 100); r++)
				{
					if (!strcmp(current->author + ADDlist[j] + r, current->next->author + ADDlist[j + 1] + r)) {
						i++; break;
					}
						
					else if (tolower(* (current->author + ADDlist[j] + r)) < tolower(* (current->next->author + ADDlist[j + 1] + r)))
					{
						book tmp;
						int ADDtmp;
						book* pnext = current->next;
						tmp = *current->next;

						*current->next = *current;
						current->next->next = tmp.next;
						*current = tmp;
						current->next = pnext;

						ADDtmp = ADDlist[j];
						ADDlist[j] = ADDlist[j + 1];
						ADDlist[j + 1] = ADDtmp;

						break;
					}
					else if (tolower(* (current->author + ADDlist[j] + r)) > tolower( * (current->next->author + ADDlist[j + 1] + r)))
					{
						i++; break; 
					}
				}
				current = current->next;
			}
		}
	else if (c == 'f')
		for (int i = 0; i != n - 1;)
		{
			i = 0;
			current = first;
			for (int j = 0; j < n - 1; j++)
			{
				for (int r = 0; (r < 100); r++)
				{
					if (!strcmp(current->author + ADDlist[j] + r, current->next->author + ADDlist[j + 1] + r)) {
						i++; break;
					}
					else if (tolower(* (current->author + ADDlist[j] + r)) > tolower(*(current->next->author + ADDlist[j + 1] + r)))
					{
						book tmp;
						int ADDtmp;
						book* pnext = current->next;
						tmp = *current->next;

						*current->next = *current;
						current->next->next = tmp.next;
						*current = tmp;
						current->next = pnext;

						ADDtmp = ADDlist[j];
						ADDlist[j] = ADDlist[j + 1];
						ADDlist[j + 1] = ADDtmp;

						break;
					}
					if (tolower(*(current->author + ADDlist[j] + r)) < tolower(* (current->next->author + ADDlist[j + 1] + r)))
					{
						i++; break;
					}
				}
				current = current->next;
			}
		}
	else fprintf(stderr, "Error. The order argument is invalid.");
	free(ADDlist);
}

void cleanstrs(book* first, book *from)
{
	char buffer[40], buffer2[40];
	char* pbeg;
	book* current = first;
	while(current != NULL)
	{
		if (*current->author == ' ' || *current->author == '	' || *current->author == '\n')
		{
			pbeg = current->author;
			while (*pbeg == ' ' || *pbeg == '	' || *pbeg == '\n')
				pbeg++;
			strcpy(buffer, pbeg);
			strcpy(current->author, buffer);
		}
		if (*current->book == ' ' || *current->book == '	' || *current->book == '\n')
		{
			pbeg = current->book;
			while (*pbeg == ' ' || *pbeg == '	' || *pbeg == '\n')
				pbeg++;
			strcpy(buffer2, pbeg);
			strcpy(current->book, buffer2);
		}
		current = current->next;
	}
	current = first;
	int ctr = 0;
	while (current != NULL)
	{
		for (int i = 0; i < strlen(current->author); i++)
			if (*(current->author + i) == ';')
			{
				ctr++; break;
			}
		if (!ctr)
			strcat(current->author, ";");
		current = current->next;
	}
	current = first;
		while (current != NULL)
		{
		for (int i = 0; i < strlen(current->book); i++)
			if (*(current->book + i)== ';')
				{ctr++; break;}
		if (!ctr)
			strcat(current->book, ";"); 
		current = current->next;
	}
	int amaxlen = 7, bmaxlen = 12;
	current = first;
	while (current != NULL)
	{
		if (strlen(current->author) > amaxlen)
			amaxlen = strlen(current->author);
		if (strlen(current->book) > bmaxlen)
			bmaxlen = strlen(current->book);
		current = current->next;
	}
	current = first;
	while (current != NULL)
	{
		for (int j = amaxlen - strlen(current->author), k = 0; k < j; k++)
			strcat(current->author, " ");
		for (int j = bmaxlen - strlen(current->book), k = 0; k < j; k++)
			strcat(current->book, " ");
		current = current->next;
	}
}

book* new_elements(book* first, char cond)
{
	char  c = 0; int n = 0;
	book* current = first, * element = NULL;
	/*printf("Enter from the keyboard or a file (k/f): ");
	do
	{
		c = fgetc(stdin);
		getchar();
		if (c != 'k' && c != 'f')
			printf("Invalid argument.\nPlease, enter \"k\" or \"f\": ");
	} while (c != 'k' && c != 'f');

	if (c == 'k')
	{*/
		printf("How many? (amount): ");
		do
		{
			scanf_s("%d", &n);
			if (n < 1)
				printf("Invalid argument.\nPlease, enter a positive integer: ");
		} while (n < 1);

		int listlen = 0;
		book* prev = first, * currfirst = first;
		for (; current != NULL; listlen++)
			current = current->next;
		int* ADDlist = NULL, * ADDtmp;
		getchar();
		for (int k = 0; k < n; k++)
		{
			element = (book*)malloc(sizeof(book));
			element->next = NULL;
			if (first == NULL) {
				first = element;
				currfirst = first;
				prev = first;
				current = first;
				listlen = 1;
			}

			printf("For #%d element\n", k + 1);
			printf("Enter author's full name: ");
			gets(element->author);
			printf("Enter book's name: ");
			gets(element->book);
			printf("Enter the publication year: ");
			scanf("%d", &element->year);
			printf("Enter the number of pages: ");
			scanf("%d", &element->pages);
			printf("Enter the price: ");
			scanf("%lf", &element->price);
			getchar();
			ADDtmp = getlastnames(element, 1);
			ADDlist = getlastnames(currfirst, listlen);
			int i = 0;
			if (cond == 'b')
			{
				current = currfirst;
				for (int j = 0; j < listlen - 1; j++)
				{
					for (int r = 0; (r < 100); r++)
					{
						if (tolower(*(current->author + ADDlist[j] + r)) < tolower(*(element->author + *ADDtmp + r)))
						{
							if (current == currfirst)
							{
								element->next = currfirst;
								currfirst = element;
								listlen++;
							}
							else
							{
								element->next = current;
								prev->next = element;
								listlen++;
							}
							i++;
							break;
						}
						else if (tolower(*(current->author + ADDlist[j] + r)) > tolower(*(element->author + *ADDtmp + r)))
							break;
					}
					if (i)
						break;
					prev = current;
					current = current->next;
				}
			}
			else
			{
				current = currfirst;
				for (int j = 0; j < listlen - 1; j++)
				{
					for (int r = 0; (r < 100); r++)
					{
						if (tolower(*(current->author + ADDlist[j] + r)) > tolower(*(element->author + *ADDtmp + r)))
						{
							if (current == currfirst)
							{
								element->next = currfirst;
								currfirst = element;
								listlen++;
							}
							else
							{
								element->next = current;
								prev->next = element;
								listlen++;
							}
							i++;
							break;
						}
						else if (tolower(*(current->author + ADDlist[j] + r)) < tolower(*(element->author + *ADDtmp + r)))
							break;
					}
					if (i)
						break;
					prev = current;
					current = current->next;
				}
			}
			current = currfirst;
			if (!i)
			{
				while (current->next != NULL)
					current = current->next;
				current->next = element;
				element->next = NULL;
			}
			free(ADDlist); free(ADDtmp);
		}
		first = currfirst;
		cleanstrs(first, first);
	/*}
	else
	{
		FILE* input; int tmplistlen = 0, * ADDlist = NULL, * ADDtmp, listlen = 0, ctr = 0;
		char str[Books * RLen], path[500];
		book* tmplist = NULL, * tmpcurrent = NULL, * tmp;
		printf("Enter the path to the file: ");
		do
		{
			gets(path);
			input = fopen(path, "r");
			if (input == NULL) printf("Failed to open the file.\nMake sure the path is valid and try again: ");
		} while (input == NULL);
		getfile(input, str);
		fclose(input);

		tmplist = getbooksio(str, tmplist, 'i', "anything");
		if (first == NULL)
		{
			first = (book*)malloc(sizeof(book));
			*first = *tmplist;
			first->next = NULL;
			tmpcurrent = tmplist->next;
		}
		else
			tmpcurrent = tmplist;
		book* currfirst = first, * prev = first;

		for (current = tmplist; current != NULL; tmplistlen++)
			current = current->next;
		for (current = first; current != NULL; listlen++)
			current = current->next;

		int i = 0;
		ADDtmp = getlastnames(tmplist, tmplistlen);
		for (i = 0; tmpcurrent != NULL; i++)
		{
			ctr = 0;
			if (cond == 'b')
			{
				ADDlist = getlastnames(currfirst, listlen);
				current = currfirst;
				for (int j = 0; j < listlen; j++)
				{
					for (int r = 0; (r < 100); r++)
					{
						if (tolower(*(current->author + ADDlist[j] + r)) < tolower(*(tmpcurrent->author + ADDtmp[i] + r)))
						{
							if (current == currfirst)
							{
								tmp = (book*)malloc(sizeof(book));
								*tmp = *tmpcurrent;
								tmp->next = currfirst;
								currfirst = tmp;
								listlen++;
							}
							else
							{
								tmp = (book*)malloc(sizeof(book));
								*tmp = *tmpcurrent;
								tmp->next = current;
								prev->next = tmp;
								listlen++;
							}
							ctr++;
							break;
						}
						else if (tolower(*(current->author + ADDlist[j] + r)) > tolower(*(tmpcurrent->author + ADDtmp[i] + r)))
							break;
					}
					if (ctr)
						break;
					prev = current;
					current = current->next;
				}
			}
			if (cond == 'f')
			{
				ADDlist = getlastnames(currfirst, listlen);
				current = currfirst;
				for (int j = 0; j < listlen; j++)
				{
					for (int r = 0; (r < 100); r++)
					{
						if (tolower(*(current->author + ADDlist[j] + r)) > tolower(*(tmpcurrent->author + ADDtmp[i] + r)))
						{
							if (current == currfirst)
							{
								tmp = (book*)malloc(sizeof(book));
								*tmp = *tmpcurrent;
								tmp->next = currfirst;
								currfirst = tmp;
								listlen++;
							}
							else
							{
								tmp = (book*)malloc(sizeof(book));
								*tmp = *tmpcurrent;
								tmp->next = current;
								prev->next = tmp;
								listlen++;
							}
							ctr++;
							break;
						}
						else if (tolower(*(current->author + ADDlist[j] + r)) < tolower(*(tmpcurrent->author + ADDtmp[i] + r)))
							break;
					}
					if (ctr)
						break;
					prev = current;
					current = current->next;
				}
			}
			if (!ctr && i)
			{
				tmp = (book*)malloc(sizeof(book));
				*tmp = *tmpcurrent;
				current = currfirst;
				while (current->next != NULL)
					current = current->next;
				current->next = tmp;
				tmp->next = NULL;
			}
			if (i) free(ADDlist);
			tmpcurrent = tmpcurrent->next;
		}
		freelist(tmplist);
		free(ADDtmp);
		cleanstrs(currfirst, currfirst);
		first = currfirst;
	}*/
return first;
}

book* cond_delete(book* first)
{
	info list = { first, first };
	book* prev = first;
	while (list.current != NULL)
	{
		if (list.current->CONDITION)
		{
			if (list.current == list.first)
			{
				list.first = list.current->next;
				list.current = list.current->next;
				free(prev);
				prev = list.current;
				continue;
			}
			else
			{
				prev->next = list.current->next;
				free(list.current);
				list.current = prev->next;
				continue;
			}
		}
		prev = list.current;
		list.current = list.current->next;
	}
	return list.first;
}

void freelist(book* first)
{
	if (first != NULL)
		freelist(first->next);
	else return;
	free(first);
}

