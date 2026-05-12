#include <cbm.h>
#include <conio.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 20
#define MAX_NAME 16
#define MAX_OPTIONS 5
#define MAX_OPTIONS2 3
#define MAX_SAVE_ATTEMPTS 5

const char *options[MAX_OPTIONS] = {
    "Pridat zbozi",
    "Vypsat seznam",
    "Upravit polozku",
    "Smazat polozku",
    "Konec"};

const char *options2[MAX_OPTIONS2] = {
    "Smazat podle ID",
    "Smazat podle nazvu",
    "Zpet"};

typedef struct
{
    unsigned char id;
    char name[MAX_NAME];
    unsigned char price;
    unsigned char stock;
} Item;

Item items[MAX_ITEMS];
static char save_line[64];
static unsigned char item_file_missing;

static int parse_item_line(const char *line, Item *item)
{
    unsigned char id;
    unsigned char price;
    unsigned char stock;
    char name[MAX_NAME];

    if (sscanf(line, "%hhu,%15[^,],%hhu,%hhu",
               &id,
               name,
               &price,
               &stock) != 4)
    {
        return 0;
    }

    item->id = id;
    strncpy(item->name, name, MAX_NAME - 1);
    item->name[MAX_NAME - 1] = '\0';
    item->price = price;
    item->stock = stock;
    return 1;
}

static int names_equal_ignore_case(const char *left, const char *right)
{
    char lc;
    char rc;

    while (*left != '\0' && *right != '\0')
    {
        lc = *left;
        rc = *right;

        if (lc >= 'a' && lc <= 'z')
            lc -= 'a' - 'A';
        if (rc >= 'a' && rc <= 'z')
            rc -= 'a' - 'A';

        if (lc != rc)
            return 0;

        left++;
        right++;
    }

    return *left == '\0' && *right == '\0';
}

static unsigned char item_file_exists(void)
{
    unsigned char status;
    struct cbm_dirent dirent;

    status = cbm_opendir(2, 8, "$0:items");
    if (status != 0)
        return 0;

    while (cbm_readdir(2, &dirent) == 0)
    {
        if (names_equal_ignore_case(dirent.name, "ITEMS"))
        {
            cbm_closedir(2);
            return 1;
        }
    }

    cbm_closedir(2);
    return 0;
}

static void print_drive_error(const char *prefix)
{
    cputs(prefix);
    cprintf(" (%u)\n", _oserror);
}

// ------------------- MENU -------------------

void print_logo()
{
    gotoxy(0, 0);
    cputs("AdavaSoftware: Pokladna: Menu\n");
    gotoxy(0, 1);
    cputs("----------------------------------------\n");
}

int menu(const char *opts[], int n)
{
    int selected = 0;
    unsigned char key;
    int i;

    clrscr();
    while (1)
    {
        print_logo();
        for (i = 0; i < n; i++)
        {
            gotoxy(1, i + 3);
            cputc(i == selected ? '>' : ' ');
            cprintf(" %s", opts[i]);
        }

        key = cgetc();
        if (key == 145 && selected > 0)
            selected--;
        else if (key == 17 && selected < n - 1)
            selected++;
        else if (key == 13)
            return selected;
    }
}

// ------------------- RAM OPERACE -------------------

void load_items(unsigned char silent)
{
    int handle = 1;
    int idx = 0;
    unsigned char c;
    unsigned char status;
    char buffer[64];
    int buf_idx = 0;

    memset(items, 0, sizeof(items));
    buffer[0] = '\0';
    item_file_missing = 0;

    if (!item_file_exists())
    {
        item_file_missing = 1;
        if (!silent)
            cputs("Soubor ITEMS neexistuje, vytvori se pri prvnim ulozeni.\n");
        return;
    }

    status = cbm_open(handle, 8, CBM_READ, "0:items,s");
    if (status != 0)
    {
        if (!silent)
            print_drive_error("Chyba pri otevreni souboru");
        return;
    }

    while (cbm_read(handle, &c, 1) > 0 && idx < MAX_ITEMS)
    {
        if (c == '\r' || c == '\n')
        {
            buffer[buf_idx] = '\0';
            buf_idx = 0;

            if (strcmp(buffer, "END") == 0)
                break;

            if (parse_item_line(buffer, &items[idx]))
            {
                idx++;
            }
        }
        else
        {
            if (buf_idx < sizeof(buffer) - 1)
                buffer[buf_idx++] = c;
        }
    }

    if (buf_idx > 0 && idx < MAX_ITEMS)
    {
        buffer[buf_idx] = '\0';
        if (strcmp(buffer, "END") != 0 && parse_item_line(buffer, &items[idx]))
        {
            idx++;
        }
    }

    cbm_close(handle);

    if (!silent && idx == MAX_ITEMS && strcmp(buffer, "END") != 0)
    {
        cputs("Varovani: Soubor mohl byt poskozen!\n");
    }
    else if (!silent)
    {
        cputs("Polozky nacteny.\n");
    }
}

unsigned char save_all_items(unsigned char silent)
{
    int i, len;

    if (!silent)
        cputs("Ukladam ...\n");
    printf("\n");

    if (!item_file_missing && item_file_exists())
    {
        if (cbm_open(15, 8, 15, "S:ITEMS") == 0)
        {
            cbm_close(15);
        }
    }

    if (cbm_open(1, 8, CBM_WRITE, "@0:items,s") != 0)
    {
        if (!silent)
            print_drive_error("Chyba pri otevreni souboru pro zapis");
        return 0;
    }

    for (i = 0; i < MAX_ITEMS && items[i].id != 0; i++)
    {
        len = sprintf(save_line, "%d,%s,%d,%d",
                      items[i].id,
                      items[i].name,
                      items[i].price,
                      items[i].stock);
        if (cbm_write(1, save_line, len) != len || cbm_write(1, "\r", 1) != 1)
        {
            cbm_close(1);
            if (!silent)
                print_drive_error("Chyba pri zapisu polozek");
            return 0;
        }
    }

    if (cbm_write(1, "END\r", 4) != 4)
    {
        cbm_close(1);
        if (!silent)
            print_drive_error("Chyba pri uzavirani souboru ITEMS");
        return 0;
    }

    cbm_close(1);
    item_file_missing = 0;

    if (!silent)
    {
        cputs("Ukladani bylo uspesne ");
        cputc(186);
        cputs("\n");
    }
    return 1;
}

void save_item(const char *name, unsigned char price, unsigned char stock)
{
    int i, slot = 0;
    unsigned char max_id = 0;

    while (slot < MAX_ITEMS && items[slot].id != 0)
        slot++;

    if (slot >= MAX_ITEMS)
    {
        cputs("Chyba: Dosazen maximalni pocet polozek.\n");
        return;
    }

    for (i = 0; i < MAX_ITEMS && items[i].id != 0; i++)
        if (items[i].id > max_id)
            max_id = items[i].id;

    items[slot].id = max_id + 1;
    strncpy(items[slot].name, name, MAX_NAME - 1);
    items[slot].name[MAX_NAME - 1] = '\0';
    items[slot].price = price;
    items[slot].stock = stock;
    printf("\n");
}

void delete_item_id(unsigned char id)
{
    int i, j;
    int found = 0;

    for (i = 0; i < MAX_ITEMS && items[i].id != 0; i++)
    {
        if (items[i].id == id)
        {
            found = 1;
            for (j = i; j < MAX_ITEMS - 1; j++)
            {
                items[j] = items[j + 1];
                if (items[j + 1].id == 0)
                    break;
            }
            memset(&items[MAX_ITEMS - 1], 0, sizeof(items[MAX_ITEMS - 1]));
            break;
        }
    }

    if (!found)
    {
        cputs("Polozka nebyla nalezena.\n");
        return;
    }

    for (i = 0; i < MAX_ITEMS && items[i].id != 0; i++)
        items[i].id = i + 1;

    printf("Polozka smazana ");
    cputc(186);
    printf("\n");
}

void delete_item_name(const char *name)
{
    int i, j;
    int found = 0;

    for (i = 0; i < MAX_ITEMS && items[i].id != 0; i++)
    {
        if (strcmp(items[i].name, name) == 0)
        {
            found = 1;
            for (j = i; j < MAX_ITEMS - 1; j++)
            {
                items[j] = items[j + 1];
                if (items[j + 1].id == 0)
                    break;
            }
            memset(&items[MAX_ITEMS - 1], 0, sizeof(items[MAX_ITEMS - 1]));
            break;
        }
    }

    if (!found)
    {
        cputs("Polozka nebyla nalezena.\n");
        return;
    }

    for (i = 0; i < MAX_ITEMS && items[i].id != 0; i++)
        items[i].id = i + 1;

    printf("Polozka smazana ");
    cputc(186);
    printf("\n");
}

void print_items(void)
{
    int i, found = 0;
    for (i = 0; i < MAX_ITEMS; i++)
    {
        if (items[i].id != 0 && items[i].name[0] != '\0')
        {
            printf("%d: %s, Cena %d, Mnozstvi %d\n",
                   items[i].id,
                   items[i].name,
                   items[i].price,
                   items[i].stock);
            found = 1;
        }
    }
    if (!found)
        cputs("Zadne polozky.\n");
}

// ------------------- MAIN -------------------

int main(void)
{
    char name[MAX_NAME];
    unsigned char price, stock, id;
    int choice, choice2;

    load_items(1);

    while (1)
    {
        clrscr();
        choice = menu(options, MAX_OPTIONS);

        if (choice == 0)
        {
            clrscr();
            printf("Nazev: ");
            scanf("%15s", name);
            printf("Cena: ");
            scanf("%hhu", &price);
            printf("Mnozstvi: ");
            scanf("%hhu", &stock);
            save_item(name, price, stock);
            save_all_items(0);
            cgetc();
        }
        else if (choice == 1)
        {
            clrscr();
            printf("Seznam zbozi:\n");
            print_items();
            cgetc();
        }
        else if (choice == 2)
        {
            clrscr();
            printf("Nic\n");
            cgetc();
        }
        else if (choice == 3)
        {
            choice2 = menu(options2, MAX_OPTIONS2);
            if (choice2 == 0)
            {
                clrscr();
                printf("ID: ");
                scanf("%hhu", &id);
                delete_item_id(id);
                save_all_items(0);
                cgetc();
            }
            else if (choice2 == 1)
            {
                clrscr();
                printf("Nazev: ");
                scanf("%15s", name);
                delete_item_name(name);
                save_all_items(0);
                cgetc();
            }
            else if (choice2 == 2)
                continue;
        }
        else if (choice == 4)
        {
            break;
        }
    }

    save_all_items(1);

    clrscr();
    printf("Pro pripadne chyby BASICu resetujte C64.\n");
    printf("Hezky den!\n");
    return 0;
}
