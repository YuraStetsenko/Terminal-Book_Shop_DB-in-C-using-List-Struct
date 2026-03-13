#include "lab10.h"

int main()
{ 
	book* first = NULL;
	char *str = (char*)calloc(10*Books*RLen, sizeof(char)), *strExample = (char*)calloc(Books*RLen, sizeof(char)), path[500], colOrd[50] = {"baynp"}, sortOrd = 'f', close = 0; int option = 0;
	FILE* input;
	do {
		printf("%sChoose from the given options:\n\
1 - Add new elements\n\
2 - Print the added elements\n\
3 - Change the sorting order (currently it's \"%s\")\n\
4 - Change the order of columns while printing (currently it's \"%s\")\n\
5 - Delete the books whose numbers of pages are less than 400\n\
6 - Close the program\n\
Your option: ", !option?"" : "\n", sortOrd == 'f' ? "forwards" : "backwards", colOrd);
		do
		{
			scanf_s("%d", &option);
			getchar();
			if (option < 1 || option > 6)
				printf("Invalid argument.\nPlease, enter a positive integer from 1 to 6: ");
		} while (option < 1 || option > 6);

		switch (option)
		{
		case 1:
			printf("From keyboard (enter \"k\") or from the file (enter \"f\"): ");
			char fork = 0;
			do
			{
				fork = fgetc(stdin);
				getchar();
				if (fork != 'k' && fork != 'f')
					printf("Invalid argument.\nPlease, enter \"k\" or \"f\": ");
			} while (fork != 'k' && fork != 'f');


			if (fork == 'k')
				first = new_elements(first, sortOrd);
			else {
				printf("Enter the path to the file: ");
				do
				{
					for (int i = 0; i < 500 && path[i] != 0; path[i] = 0, i++);
					gets(path);
					input = fopen(path, "r");
					if (input == NULL) printf("Failed to open the file.\nMake sure the path is valid and try again: ");
				} while (input == NULL);
				getfile(input, str);
				fclose(input);
				if (!first)
					first = getbooksio(str, NULL, 'i', colOrd); //i,s,g,r для заповнення структури
				else {
					book* current = first;
					for (; current->next != NULL; current = current->next);
					current->next = getbooksio(str, current->next, 'i', "anything");
				}
				sort_by_lastnames(first, sortOrd);
			}
			break;
		case 2:
			if (first) {
				cleanstrs(first, first);
				getbooksio("anything", first, 'o', colOrd);
			}
			else
				printf("The list is empty. Add some elements at first.\n");
			break;
		case 3:
			if (sortOrd == 'f')
				sortOrd = 'b';
			else
				sortOrd = 'f';
			if (first)
				sort_by_lastnames(first, sortOrd);
			break;
		case 4:
			printf("\nEnter the desired order of columns \n\
For example: \"abynp\"/\"bynpa\"/... :\n\
a - author\n\
b - book\n\
y - year\n\
n - number of pages\n\
p - price\n");
			do
			{
				for (int i = 0; i < 50 && colOrd[i] != 0; colOrd[i] = 0, i++);
				gets(colOrd);
				for (int i = 0; i < strlen(colOrd); i++)
					if (colOrd[i] != 'a' && colOrd[i] != 'b' && colOrd[i] != 'y' && colOrd[i] != 'n' && colOrd[i] != 'p' /*&& colOrd[i] != 'G'*/)
						colOrd[0] = '*';
				if (colOrd[0] == '*') printf("Invalid argument.\nMake sure the argument is valid and try again: ");
			} while (colOrd[0] == '*');
			/*if (strstr(colOrd, "G")) {
				printf("Enter the path to the example file: ");
				do
				{
					for (int i = 0; i < 500 && path[i] != 0; path[i] = 0, i++);
					gets(path);
					input = fopen(path, "r");
					if (input == NULL) printf("Failed to open the file.\nMake sure the path is valid and try again: ");
				} while (input == NULL);
				getfile(input, strExample);
				fclose(input);
			}*/
			break;
		case 5:
			if (first)
				first = cond_delete(first);
			else
				printf("The list is empty. Add some elements at first.\n");
			break;
		case 6:
			close = 1;
			break;
		}

	} while (!close);

	if (first)
		freelist(first); 
	free(str); free(strExample);
}