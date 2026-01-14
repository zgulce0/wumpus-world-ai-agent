#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BOYUT 4
#define ODA_SAYISI (BOYUT * BOYUT)

typedef struct {
    int x, y;
} Konum;

typedef struct {
    bool wumpus;
    bool cukur;
    bool altin;
    bool oyuncu;
    bool ziyaret;
} Oda;

Oda magara[BOYUT][BOYUT];
Konum oyuncu_konum;
bool altin_alindi = false;
bool ok_var = true;
bool oyun_bitti = false;
bool kazandi = false;

void magara_olustur() {
 
    for (int i = 0; i < BOYUT; i++) {
        for (int j = 0; j < BOYUT; j++) {
            magara[i][j].wumpus = false;
            magara[i][j].cukur = false;
            magara[i][j].altin = false;
            magara[i][j].oyuncu = false;
            magara[i][j].ziyaret = false;
        }
    }
    
   
    oyuncu_konum.x = 0;
    oyuncu_konum.y = 0;
    magara[oyuncu_konum.x][oyuncu_konum.y].oyuncu = true;
    magara[oyuncu_konum.x][oyuncu_konum.y].ziyaret = true;
    

    int wx, wy;
    do {
        wx = rand() % BOYUT;
        wy = rand() % BOYUT;
    } while (wx == oyuncu_konum.x && wy == oyuncu_konum.y);
    magara[wx][wy].wumpus = true;
    
  
    int ax, ay;
    do {
        ax = rand() % BOYUT;
        ay = rand() % BOYUT;
    } while ((ax == oyuncu_konum.x && ay == oyuncu_konum.y) || 
             (ax == wx && ay == wy));
    magara[ax][ay].altin = true;
    

    for (int i = 0; i < 3; i++) {
        int cx, cy;
        do {
            cx = rand() % BOYUT;
            cy = rand() % BOYUT;
        } while (magara[cx][cy].wumpus || magara[cx][cy].altin || 
                 magara[cx][cy].cukur || 
                 (cx == oyuncu_konum.x && cy == oyuncu_konum.y));
        magara[cx][cy].cukur = true;
    }
}

void algilari_goster() {
    int x = oyuncu_konum.x;
    int y = oyuncu_konum.y;
    
    printf("\n========================================\n");
    printf("  KONUM: (%d, %d)\n", x, y);
    printf("========================================\n");
    
    bool esinti = false, koku = false, parlama = false;
    
   
    if (x > 0) {
        if (magara[x-1][y].cukur) esinti = true;
        if (magara[x-1][y].wumpus) koku = true;
    }
    if (x < BOYUT-1) {
        if (magara[x+1][y].cukur) esinti = true;
        if (magara[x+1][y].wumpus) koku = true;
    }
    if (y > 0) {
        if (magara[x][y-1].cukur) esinti = true;
        if (magara[x][y-1].wumpus) koku = true;
    }
    if (y < BOYUT-1) {
        if (magara[x][y+1].cukur) esinti = true;
        if (magara[x][y+1].wumpus) koku = true;
    }
    
    if (magara[x][y].altin && !altin_alindi) parlama = true;
    
   
    printf("\n");
    if (esinti) printf("  [!] ESINTI hissediyorsunuz - Yakinlarda CUKUR var!\n");
    if (koku) printf("  [!] Pis KOKU aliyorsunuz - Yakinlarda WUMPUS var!\n");
    if (parlama) printf("  [*] PARLAMA goruyorsunuz - Burada ALTIN var!(Altini almak icin G tusuna basin!)\n");
    if (!esinti && !koku && !parlama) printf("  [ ] Her sey sakin gorunuyor.\n");
    
    printf("\n");
    if (altin_alindi) printf("  [+] Altini tasiyorsunuz! (0,0)'a donun!\n");
    if (ok_var) printf("  [+] 1 ok var\n");
    else printf("  [-] Ok kalmadi\n");
    printf("========================================\n");
}

void oyunu_goster() {
    printf("\n");
    printf("  +---+---+---+---+\n");
    for (int j = 0; j < BOYUT; j++) {
        printf("  |");
        for (int i = 0; i < BOYUT; i++) {
            if (magara[i][j].oyuncu) {
                printf(" O |");
            } else if (magara[i][j].ziyaret) {
                printf(" . |");
            } else {
                printf(" ? |");
            }
        }
        printf("\n  +---+---+---+---+\n");
    }
    printf("\n  O = Siz  |  . = Ziyaret edildi  |  ? = Bilinmiyor\n");
}

void oyuncu_hareketleri() {
    printf("\nKomutlar: [W]Yukari [S]Asagi [A]Sol [D]Sag [G]Al [O]Ok [Q]Cikis\n");
    printf("Seciminiz: ");
}

void ok_at() {
    if (!ok_var) {
        printf("\n[!] Okun kalmadi!\n");
        return;
    }
    
    printf("\nHangi yone ok atacaksiniz? [W]Yukari [S]Asagi [A]Sol [D]Sag: ");
    char yon;
    scanf(" %c", &yon);
    
    int hedef_x = oyuncu_konum.x;
    int hedef_y = oyuncu_konum.y;
    
    if (yon == 'w') hedef_y--;
    else if (yon == 's') hedef_y++;
    else if (yon == 'a') hedef_x--;
    else if (yon == 'd') hedef_x++;
    else {
        printf("[!] Gecersiz yon!\n");
        return;
    }
    
    ok_var = false;
    
    if (hedef_x < 0 || hedef_x >= BOYUT || hedef_y < 0 || hedef_y >= BOYUT) {
        printf("\n[X] Ok duvara carpti ve kayboldu!\n");
        return;
    }
    
    if (magara[hedef_x][hedef_y].wumpus) {
        printf("\n[***] WUMPUS'U VURDUNUZ! Wumpus oldu!\n");
        magara[hedef_x][hedef_y].wumpus = false;
    } else {
        printf("\n[X] Ok hedefi iskaladi!\n");
    }
}

void oyunu_oyna() {
    char hamle;
    
   
    oyunu_goster();
    algilari_goster();
    
    while (!oyun_bitti) {
        oyuncu_hareketleri();
        scanf(" %c", &hamle);
        
        int yeni_x = oyuncu_konum.x;
        int yeni_y = oyuncu_konum.y;
        
        switch (hamle) {
            case 'w': yeni_y--; break;
            case 's': yeni_y++; break;
            case 'a': yeni_x--; break;
            case 'd': yeni_x++; break;
            case 'g':
                if (magara[oyuncu_konum.x][oyuncu_konum.y].altin && !altin_alindi) {
                    altin_alindi = true;
                    printf("\n[***] Altini aldiniz! Simdi baslangic noktasina (0,0) donun!\n\n");
                } else {
                    printf("\n[!] Burada alinacak altin yok!\n\n");
                }
                oyunu_goster();
                algilari_goster();
                continue;
            case 'o':
                ok_at();
                printf("\n");
                oyunu_goster();
                algilari_goster();
                continue;
            case 'q':
                printf("\n[!] Oyundan cikiliyor...\n");
                oyun_bitti = true;
                continue;
            default:
                printf("\n[!] Gecersiz komut!\n\n");
                oyunu_goster();
                algilari_goster();
                continue;
        }
        
       
        if (yeni_x < 0 || yeni_x >= BOYUT || yeni_y < 0 || yeni_y >= BOYUT) {
            printf("\n[!] Duvara carptiniz! Hareket edemezsiniz.\n\n");
            oyunu_goster();
            algilari_goster();
            continue;
        }
        
       
        magara[oyuncu_konum.x][oyuncu_konum.y].oyuncu = false;
        oyuncu_konum.x = yeni_x;
        oyuncu_konum.y = yeni_y;
        magara[oyuncu_konum.x][oyuncu_konum.y].oyuncu = true;
        magara[oyuncu_konum.x][oyuncu_konum.y].ziyaret = true;
        
   
        if (magara[oyuncu_konum.x][oyuncu_konum.y].wumpus) {
            printf("\n");
            printf("========================================\n");
            printf("   WUMPUS SIZI YEDI! OLDUNUZ!\n");
            printf("========================================\n");
            oyun_bitti = true;
        } else if (magara[oyuncu_konum.x][oyuncu_konum.y].cukur) {
            printf("\n");
            printf("========================================\n");
            printf("   CUKURA DUSTUNUZ! OLDUNUZ!\n");
            printf("========================================\n");
            oyun_bitti = true;
        } else {
         
            if (altin_alindi && oyuncu_konum.x == 0 && oyuncu_konum.y == 0) {
                printf("\n");
                printf("========================================\n");
                printf("   TEBRIKLER! KAZANDINIZ!\n");
                printf("   Altinla guvenle cikisa ulastiniz!\n");
                printf("========================================\n");
                kazandi = true;
                oyun_bitti = true;
            } else {
          
                printf("\n");
                oyunu_goster();
                algilari_goster();
            }
        }
    }
    
    if (kazandi) {
        printf("\n*** Basariyla tamamladiniz! ***\n");
    } else if (hamle != 'q') {
        printf("\n*** Oyun bitti. Tekrar deneyin! ***\n");
    }
}

int main() {
    srand(time(NULL));
    
    printf("\n");
    printf("========================================\n");
    printf("     WUMPUS DUNYASINA HOS GELDINIZ     \n");
    printf("========================================\n");
    printf("\n");
    printf("AMAC: Altini bulup baslangic noktasina\n");
    printf("      (0,0) geri donun!\n");
    printf("\n");
    printf("TEHLIKELER:\n");
    printf("  - Wumpus: Sizi yer\n");
    printf("  - Cukurlar: Icine dusersiniz\n");
    printf("\n");
    printf("IPUCLARI:\n");
    printf("  - Cukur yakininda ESINTI hissedersiniz\n");
    printf("  - Wumpus yakininda KOKU alirsiniz\n");
    printf("  - Altin BULUNDUGUNUZ ODADA PARLAMA gorursunuz\n");
    printf("\n");
    printf("1 adet okunuz var. Dikkatli kullanin!\n");
    printf("========================================\n");
    printf("\nOyun basliyor...\n");
    
    magara_olustur();
    oyunu_oyna();
    
    return 0;
}
