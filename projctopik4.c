#include <stdio.h>
#include <string.h>

void pengurutanLeaderBoard(char NamaPemain[][11], int Skor[], int TotalPemain) {
    for (int i =0; i<TotalPemain-1; i++) {
        int max=i;
        for( int j=i+1; j<TotalPemain; j++){
            if(Skor[j]>Skor[max]) {
                max = j;
            }
        }
        int t=Skor[i];
        Skor[i]=Skor[max];
        Skor[max]=t;

        char temp[11];
        strcpy(temp, NamaPemain[i]);
        strcpy(NamaPemain[i], NamaPemain[max]);
        strcpy(NamaPemain[max], temp);

    }
}

void cariPemain ( char NamaPemain[][11], int Skor[], int TotalPemain) {
    char Target[100];
    int status = 0;

    printf ("================= Pencarian Username =========== \n");
    printf ("Masukkan Username yang dicari :");
    fgets (Target, sizeof(Target), stdin);
    Target[strcspn(Target, "\n")] = 0;

    for (int i =0; i< TotalPemain; i++) {
        if (strcmp(NamaPemain[i], Target) == 0) {
            printf("* Status * -------->        Username Ditemukan ! \n");
            printf ("Detail pengguna ------>   |Username : %s | Rank : %d | Skor : %d| \n", NamaPemain[i], i+1, Skor[i]);
            status = 1;
        }
    }
    if (status == 0) {
        printf( "UPS!\nData yang kamu masukkan tidak ada, Masukkan username dengan benar! \n");
    }
}

int main(){
	int TotalPemain;
	int PanjangString = 10;
	
	printf("Masukkan jumlah pemain : ");
	scanf("%d", &TotalPemain);
	int cekBuffer;
    while ((cekBuffer = getchar()) != '\n' && cekBuffer != EOF);
    
	char NamaPemain[TotalPemain][PanjangString + 1];
	int Skor[TotalPemain];
	char cekString[100];
    printf("==================================\n");

    for(int i = 0; i < TotalPemain; i++){
	    do{
            printf("Masukkan Nama Pemain ke %d : ", i+1);
            fgets(cekString, sizeof(cekString), stdin);
            cekString[strcspn(cekString, "\n")] = 0;

            if(strlen(cekString) > PanjangString){
                printf("\nNama terlalu panjang (Maksimal %d) \n", PanjangString);
            }
            else if(strlen(cekString) == 0){
                printf("Nama tidak boleh kosong! \n");
            }
        } while(strlen(cekString) > PanjangString || strlen(cekString) == 0);
        strcpy(NamaPemain[i], cekString);
        do{
        printf("Masukkan skor pemain ke %d : ", i+1);
        scanf("%d", &Skor[i]);
        while ((cekBuffer = getchar()) != '\n' && cekBuffer != EOF);
        if(Skor[i] < 0 || Skor[i] > 999){
            printf("Skor harus berada pada rentang 0-999 \n");
            }
        } while(Skor[i] < 0 || Skor[i] > 999);
	}

    printf("================================== \n");
    pengurutanLeaderBoard(NamaPemain, Skor, TotalPemain);
	printf("\n--- Tabel Skor Terurut ---\n");
    printf("\n|Rank  |  Username   |Skor|\n");
    for (int x = 0; x < TotalPemain ; x++) {
        
        printf("| %-3d. |%-12s | %-3d| \n", x + 1, NamaPemain[x], Skor[x]);
    }

    printf("\n================================== \n");

    char pilihan;
    do {
        printf ("\nApakah ingin mencari username pemain? \n");
        printf("ketik 'n' jika tidak ingin mencari\n"
                  "ketik 'y' jika ingin mencari \n");
        printf("\nMasukkan jawaban : ");
        scanf(" %c", &pilihan);
        while ((cekBuffer = getchar()) != '\n' && cekBuffer != EOF);

        if (pilihan == 'y') {
            cariPemain (NamaPemain, Skor, TotalPemain);
        } else if (pilihan != 'n') {
            printf("\nPilihan Invalid! Masukkan karakter y atau n saja\n");
        }
    } while (pilihan != 'n');
    printf("\n                          Program Selesai");

    return 0;
}