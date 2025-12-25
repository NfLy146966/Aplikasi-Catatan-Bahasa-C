/*
Nama    :M.Khulaefi
NIM     :250604039
Kelas   :TK-D
Tugas   :Proyek Praktikum (Aplikasi Catatan)
*/

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <direct.h>

int maks_catatan = 100;
int maks_judul = 50;
int maks_isi = 500;
int maks_namafile = 100;

struct Note
{
    char title[50];
    char content[500];
    char filename[100];
    char date[20];
};

struct Note *notes;
int note_count = 0;

void display_menu();
void login();
void write_note();
void read_note();
void search_notes();
void list_notes();
void edit_note();
void delete_note();
void save_notes_to_file();
void load_notes_from_file();
void get_current_date(char *buffer);
void generate_filename(char *buffer, int index);
int login_attempt();

int main()
{
    _mkdir("output");
    notes = malloc(maks_catatan * sizeof(struct Note));
    if (!notes)
    {
        printf("Gagal mengalokasikan memori.\n");
        return 1;
    }
    load_notes_from_file();
    if (!login_attempt())
    {
        printf("Login gagal. Keluar program.\n");
        free(notes);
        return 1;
    }

    int choice;
    do
    {
        display_menu();
        printf("\nPilih menu (1-7): ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice)
        {
        case 1:
            write_note();
            break;
        case 2:
            read_note();
            break;
        case 3:
            search_notes();
            break;
        case 4:
            list_notes();
            break;
        case 5:
            edit_note();
            break;
        case 6:
            delete_note();
            break;
        case 7:
            save_notes_to_file();
            printf("\tKeluar program.\n");
            break;
        default:
            printf("\tPilihan tidak valid.\n");
        }
    } while (choice != 7);

    return 0;
}

void display_menu()
{
    printf("\t____________________________________________________\n");
    printf("\n\t==========|| Aplikasi Catatan Harian ||=============\n");
    printf("\t____________________________________________________\n\n");
    printf("\t|| 1. Tulis Catatan                               ||\n");
    printf("\t|| 2. Baca Catatan                                ||\n");
    printf("\t|| 3. Cari Catatan                                ||\n");
    printf("\t|| 4. Daftar Catatan                              ||\n");
    printf("\t|| 5. Edit Catatan                                ||\n");
    printf("\t|| 6. Hapus Catatan                               ||\n");
    printf("\t|| 7. Keluar                                      ||\n");
    printf("\t====================================================");
}

int login_attempt()
{
    char username[20], password[20];
    char *valid_user = "hulef";
    char *valid_pass = "0109";
    int attempts = 3;

    int i;
    for (i = 0; i < attempts; i++)
    {
        printf("\n\t====================================================\n");
        printf("\t<<<<<<<<<<<<<|| Login Juluk Semeton ||>>>>>>>>>>>>>>\n");
        printf("\t====================================================\n");
        printf("\n\tUsername: ");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = 0;

        printf("\tPassword: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = 0;

        if (strcmp(username, valid_user) == 0 && strcmp(password, valid_pass) == 0)
        {
            printf("\tLogin berhasil!\n");
            return 1;
        }
        else
        {
            printf("\tLogin gagal. Sisa percobaan: %d\n", attempts - i - 1);
        }
    }
    return 0;
}

void write_note()
{
    if (note_count >= maks_catatan)
    {
        printf("\tMaksimal catatan tercapai.\n");
        return;
    }

    printf("\tJudul catatan: ");
    fgets(notes[note_count].title, maks_judul, stdin);
    notes[note_count].title[strcspn(notes[note_count].title, "\n")] = 0;

    printf("\tIsi catatan: ");
    fgets(notes[note_count].content, maks_isi, stdin);
    notes[note_count].content[strcspn(notes[note_count].content, "\n")] = 0;

    get_current_date(notes[note_count].date);
    generate_filename(notes[note_count].filename, note_count);

    // Save to file
    FILE *fp = fopen(notes[note_count].filename, "w");
    if (fp)
    {
        fprintf(fp, "\tJudul: \t%s\n", notes[note_count].title);
        fprintf(fp, "\tTanggal: \t%s\n", notes[note_count].date);
        fprintf(fp, "\tIsi:\n\t%s\n", notes[note_count].content);
        fclose(fp);
        printf("\tCatatan disimpan di %s\n", notes[note_count].filename);
        note_count++;
        save_notes_to_file(); // Save index after adding note
    }
    else
    {
        printf("\tGagal menyimpan catatan.\n");
    }
}

void read_note()
{
    char title[maks_judul];
    printf("\tJudul catatan yang ingin dibaca: ");
    fgets(title, maks_judul, stdin);
    title[strcspn(title, "\n")] = 0;

    int i;
    for (i = 0; i < note_count; i++)
    {
        if (strcmp(notes[i].title, title) == 0)
        {
            printf("\tJudul: %s\n", notes[i].title);
            printf("\tTanggal: %s\n", notes[i].date);
            printf("\tIsi:\n\t%s\n", notes[i].content);
            return;
        }
    }
    printf("\tCatatan tidak ditemukan.\n");
}

void search_notes()
{
    char keyword[100];
    printf("\tKata kunci pencarian: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    int found = 0;
    int i;
    for (i = 0; i < note_count; i++)
    {
        if (strstr(notes[i].title, keyword) || strstr(notes[i].content, keyword))
        {
            printf("\tDitemukan: %s (%s)\n", notes[i].title, notes[i].date);
            found = 1;
        }
    }
    if (!found)
    {
        printf("\tTidak ada catatan yang cocok.\n");
    }
}

void list_notes()
{
    if (note_count == 0)
    {
        printf("\tTidak ada catatan.\n");
        return;
    }
    int i;
    for (i = 0; i < note_count; i++)
    {
        printf("%d. %s - %s\n", i + 1, notes[i].title, notes[i].date);
    }
}

void save_notes_to_file()
{
    _mkdir("output");
    FILE *fp = fopen("output/notes_index.dat", "wb");
    if (fp)
    {
        fwrite(&note_count, sizeof(int), 1, fp);
        fwrite(notes, sizeof(struct Note), note_count, fp);
        fclose(fp);
        printf("\tData disimpan.\n");
    }
    else
    {
        printf("\tGagal menyimpan data.\n");
    }
}

void load_notes_from_file()
{
    FILE *fp = fopen("notes_index.dat", "rb");
    if (!fp)
    {
        fp = fopen("output/notes_index.dat", "rb");
    }
    if (fp)
    {
        fread(&note_count, sizeof(int), 1, fp);
        fread(notes, sizeof(struct Note), note_count, fp);
        fclose(fp);
        printf("\tData dimuat.\n");
    }
}

void get_current_date(char *buffer)
{
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", tm);
}

void generate_filename(char *buffer, int index)
{
    sprintf(buffer, "output/note_%d.txt", index);
}

void edit_note()
{
    char title[maks_judul];
    printf("\tJudul catatan yang ingin diedit: ");
    fgets(title, maks_judul, stdin);
    title[strcspn(title, "\n")] = 0;

    int i;
    for (i = 0; i < note_count; i++)
    {
        if (strcmp(notes[i].title, title) == 0)
        {
            printf("\tJudul baru: ");
            fgets(notes[i].title, maks_judul, stdin);
            notes[i].title[strcspn(notes[i].title, "\n")] = 0;

            printf("\tIsi baru: ");
            fgets(notes[i].content, maks_isi, stdin);
            notes[i].content[strcspn(notes[i].content, "\n")] = 0;

            get_current_date(notes[i].date);

            FILE *fp = fopen(notes[i].filename, "w");
            if (fp)
            {
                fprintf(fp, "\tJudul: %s\n", notes[i].title);
                fprintf(fp, "\tTanggal: %s\n", notes[i].date);
                fprintf(fp, "\tIsi:\n%s\n", notes[i].content);
                fclose(fp);
                printf("\tCatatan berhasil diedit.\n");
                save_notes_to_file(); // Save index after editing
            }
            else
            {
                printf("\tGagal menyimpan catatan.\n");
            }
            return;
        }
    }
    printf("\tCatatan tidak ditemukan.\n");
}

void delete_note()
{
    char title[maks_judul];
    printf("\tJudul catatan yang ingin dihapus: ");
    fgets(title, maks_judul, stdin);
    title[strcspn(title, "\n")] = 0;

    int i;
    for (i = 0; i < note_count; i++)
    {
        if (strcmp(notes[i].title, title) == 0)
        {
            // Delete file
            if (remove(notes[i].filename) == 0)
            {
                printf("\tFile catatan dihapus.\n");
            }
            else
            {
                printf("\tGagal menghapus file catatan.\n");
            }

            int j;
            for (j = i; j < note_count - 1; j++)
            {
                notes[j] = notes[j + 1];
            }
            note_count--;
            printf("\tCatatan berhasil dihapus.\n");
            save_notes_to_file(); // Save index after deleting
            return;
        }
    }
    printf("\tCatatan tidak ditemukan.\n");
}