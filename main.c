#include <stdio.h>
#include <stdlib.h>

void loadBalance(int *balance);
void userControl();
void checkBalance(int balance);
void deposit(int *balance);
void withdraw(int *balance);
void saveBalance(int *balance);

int main() {
	
	int choice, balance=0;
	
	userControl();
	loadBalance(&balance);
	
	do {
		printf("\n========== ATM SIMULASYONU =========\n");
		printf("====================================\n");
		printf("ISLEMLER:\n");
		printf("1. Bakiye Sorgulama\n");
		printf("2. Para Yatirma\n");
		printf("3. Para Cekme\n");
		printf("0. Cikis\n");
		printf("====================================\n");
		printf("Seciminiz: ");
		if(scanf("%d", &choice)==0) {
			printf("Gecersiz bir secim yaptiniz.");
			break;
		}
		
		switch(choice) {
			case 1:
				checkBalance(balance);
				break;
			case 2:
				deposit(&balance);
				break;
			case 3:
				withdraw(&balance);
				break;
			case 0:
				printf("Cikis yapiliyor...");
				break;
			default:
				printf("Gecersiz bir secim yaptiniz.");
		}
	} while(choice!=0);
	
	return 0;
}

void userControl() {
	int i=3, pin, temp;
	FILE *dosya;
	dosya = fopen("userPin.txt", "r");
	if(!dosya) {
		dosya = fopen("userPin.txt", "w");
		printf("ATM Simulasyonuna hos geldiniz, lutfen 4 haneli PIN olusturun: ");
		scanf("%d", &pin);
		while(pin<1000 || pin>9999) {
			printf("Girdiginiz PIN degeri 4 haneli degil, tekrar deneyin: ");
			scanf("%d", &pin);
		}
		fprintf(dosya, "%d", pin);
		fclose(dosya);
		dosya = fopen("userPin.txt", "r");
	}
	printf("Giris yapmak icin PIN'i girin: ");
	scanf("%d", &temp);
	fscanf(dosya, "%d", &pin);
	fclose(dosya);
	while(pin!=temp) {
		i--;
		if(i==0) {
			printf("Cok sayida hatali giris denemesinde bulundugunuz icin hesabiniz gecici olarak bloke edilmistir.");
			exit(0);
		}
		printf("Girdiginiz PIN dogru degil, lutfen tekrar deneyin. Kalan hakkiniz: %d\n", i);
		scanf("%d", &temp);
	}
	printf("Giris basarili, hos geldiniz!\n");
	printf("\n====================================");
}

void checkBalance(int balance) {
	printf("\n> Mevcut Hesap Bakiyeniz: %d TL\n", balance);
}

void deposit(int *balance) {
	int money;
	printf("Yatirmak istediginiz para miktarini girin: ");
	scanf("%d", &money);
	while(money<=0) {
		printf("Gecersiz bir para miktari girdiniz, lutfen tekrar deneyin: ");
		scanf("%d", &money);
	}
	*balance+=money;
	printf("Islem basariyla tamamlandi, mevcut bakiye: %d TL\n", *balance);
	
	saveBalance(balance);
}

void withdraw(int *balance) {
	int money;
	printf("Cekmek istediginiz para miktarini girin: ");
	scanf("%d", &money);
	while(money>*balance || money<=0) {
		printf("Bu islem icin bakiyeniz yetersiz, lutfen tekrar deneyin: ");
		scanf("%d", &money);
	}
	*balance-=money;
	printf("Islem basariyla tamamlandi, mevcut bakiye: %d TL\n", *balance);
	
	saveBalance(balance);
}

void loadBalance(int *balance) {
	FILE *dosya;
	dosya = fopen("userBalance.txt", "r");
	if(!dosya) {
		*balance = 0;
		dosya = fopen("userBalance.txt", "w");
		fprintf(dosya, "%d", *balance);
		fclose(dosya);
		return;
	}
	fscanf(dosya, "%d", balance);
	fclose(dosya);
}

void saveBalance(int *balance) {
	FILE *dosya;
	dosya = fopen("userBalance.txt", "w");
	fprintf(dosya, "%d", *balance);
	fclose(dosya);
}
