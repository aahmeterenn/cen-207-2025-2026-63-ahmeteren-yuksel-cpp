#include "../header/pmanagement.h"
#include <stdexcept>

void mainMenu() {
    char islem;
    double sayi1, sayi2;
    double sonuc;

    // Sonsuz döngü: Kullanýcý 'q' tuþuna basana kadar hesap makinesini çalýþtýrýr.
    while (1) {
        printf("\n=== BASIT HESAP MAKINESI ===\n");
        printf("+ : Toplama\n");
        printf("- : Cikarma\n");
        printf("* : Carpma\n");
        printf("/ : Bolme\n");
        printf("q : Cikis\n");
        printf("Islem secin: ");

        // Kullanýcýdan iþlem seçimi alýnýr
        // %c'den önceki bosluk, önceki scanf'lerden kalabilecek newline karakterlerini temizler.
        scanf(" %c", &islem);

        // Çýkýþ kontrolü
        if (islem == 'q' || islem == 'Q') {
            printf("Hesap makinesi kapatiliyor. Gule Gule!\n");
            // exit(0) programý sonlandýrýr.
            exit(0);
        }

        // Geçerli bir iþlem ise, sayýlarý al
        if (islem == '+' || islem == '-' || islem == '*' || islem == '/') {
            printf("Ilk sayiyi girin: ");
            if (scanf("%lf", &sayi1) != 1) {
                printf("Gecersiz sayi girdisi.\n");
                // Hata durumunda döngüyü yeniden baþlatmak için girdi tamponunu temizle
                while (getchar() != '\n');
                continue;
            }

            printf("Ikinci sayiyi girin: ");
            if (scanf("%lf", &sayi2) != 1) {
                printf("Gecersiz sayi girdisi.\n");
                while (getchar() != '\n');
                continue;
            }

            // Seçilen iþleme göre ilgili fonksiyonu çaðýr
            switch (islem) {
            case '+':
                sonuc = toplama(sayi1, sayi2);
                printf("\nSonuc: %.2lf + %.2lf = %.2lf\n", sayi1, sayi2, sonuc);
                break;

            case '-':
                sonuc = cikarma(sayi1, sayi2);
                printf("\nSonuc: %.2lf - %.2lf = %.2lf\n", sayi1, sayi2, sonuc);
                break;

            case '*':
                sonuc = carpma(sayi1, sayi2);
                printf("\nSonuc: %.2lf * %.2lf = %.2lf\n", sayi1, sayi2, sonuc);
                break;

            case '/':
                // Bölme fonksiyonu kendi içinde sonucu yazdýrýr.
                bolme(sayi1, sayi2);
                break;
            }
        }
        else {
            printf("Hata: Gecersiz islem secimi. Lutfen gecerli bir islem (+, -, *, /) veya 'q' girin.\n");
            // Gecersiz karakter girdisi sonrasý tamponu temizle
            while (getchar() != '\n');
        }
    }
}

    double toplama(double a, double b) {
        return a + b;
    }

    double cikarma(double a, double b) {
        return a - b;
    }

    double carpma(double a, double b) {
        return a * b;
    }

    void bolme(double a, double b) {
        if (b != 0) {
            double sonuc = a / b;
            printf("\nSonuc: %.2lf / %.2lf = %.2lf\n", a, b, sonuc);
        }
        else {
            printf("\nHata: Bir sayi sifira bolunemez.\n");
        }
    }
