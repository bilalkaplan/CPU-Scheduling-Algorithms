#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <queue>

using namespace std;

// Islem yapimiz (Struct kullanimi ogrenci projelerinin vazgecilmezidir)
struct Islem {
    int id;
    int gelisZamani;   // Arrival Time (AT)
    int patlamaZamani; // Burst Time (BT)
    int bitisZamani;   // Completion Time (CT)
    int beklemeZamani; // Waiting Time (WT)
    int donusZamani;   // Turnaround Time (TAT)
    int kalanZaman;    // Round Robin icin gerekli
};

// Vektor siralamasi icin yardimci fonksiyon (Gelis zamanina gore)
bool gelisZamaninaGoreSirala(Islem a, Islem b) {
    return a.gelisZamani < b.gelisZamani;
}

// Sonuclari ekrana basan fonksiyon
void tabloyuYazdir(vector<Islem> islemler, string algoritmaAdi) {
    cout << "\n============================================\n";
    cout << "ALGORITMA: " << algoritmaAdi << endl;
    cout << "--------------------------------------------\n";
    cout << "ID\tAT\tBT\tCT\tTAT\tWT\n";
    cout << "--------------------------------------------\n";
    
    double toplamWT = 0;
    double toplamTAT = 0;

    for (int i = 0; i < islemler.size(); i++) {
        cout << islemler[i].id << "\t" 
             << islemler[i].gelisZamani << "\t" 
             << islemler[i].patlamaZamani << "\t" 
             << islemler[i].bitisZamani << "\t" 
             << islemler[i].donusZamani << "\t" 
             << islemler[i].beklemeZamani << "\n";
        
        toplamWT += islemler[i].beklemeZamani;
        toplamTAT += islemler[i].donusZamani;
    }
    cout << "--------------------------------------------\n";
    // Ortalama sureleri yazdiriyoruz 
    cout << fixed << setprecision(2);
    cout << "Ortalama Bekleme Suresi (WT): " << toplamWT / islemler.size() << endl;
    cout << "Ortalama Donus Suresi (TAT) : " << toplamTAT / islemler.size() << endl;
    cout << "============================================\n";
}

// SJF (Shortest Job First - Non Preemptive)
void hesaplaSJF(vector<Islem> islemler) {
    int anlikZaman = 0;
    int tamamlananSayisi = 0;
    int n = islemler.size();
    
    // Islemlerin bitip bitmedigini kontrol etmek icin
    vector<bool> islemTamamlandi(n, false);

    // Tum islemler bitene kadar dongu
    while (tamamlananSayisi < n) {
        int secilenIndex = -1;
        int minSure = 999999; // Cok buyuk bir sayi atadik

        // O an gelmis olan islemler arasindan en kisa olani buluyoruz
        for (int i = 0; i < n; i++) {
            if (islemler[i].gelisZamani <= anlikZaman && !islemTamamlandi[i]) {
                if (islemler[i].patlamaZamani < minSure) {
                    minSure = islemler[i].patlamaZamani;
                    secilenIndex = i;
                }
            }
        }

        if (secilenIndex != -1) {
            // Islem bulundu, calistiriyoruz
            anlikZaman += islemler[secilenIndex].patlamaZamani;
            
            // Degerleri hesapla
            islemler[secilenIndex].bitisZamani = anlikZaman;
            islemler[secilenIndex].donusZamani = islemler[secilenIndex].bitisZamani - islemler[secilenIndex].gelisZamani;
            islemler[secilenIndex].beklemeZamani = islemler[secilenIndex].donusZamani - islemler[secilenIndex].patlamaZamani;
            
            islemTamamlandi[secilenIndex] = true;
            tamamlananSayisi++;
        } else {
            // Eger uygun islem yoksa zamani ilerlet
            anlikZaman++;
        }
    }
    tabloyuYazdir(islemler, "SJF (En Kisa Is Once)");
}

// Round Robin (RR) Algoritmasi
void hesaplaRoundRobin(vector<Islem> islemler, int quantum) {
    int anlikZaman = 0;
    int tamamlananSayisi = 0;
    int n = islemler.size();
    
    queue<int> kuyruk;
    vector<bool> kuyruktaMi(n, false);

    // Once gelis zamanina gore siraliyoruz ki kuyruga dogru sirayla atalim
    sort(islemler.begin(), islemler.end(), gelisZamaninaGoreSirala);

    // Ilk gelen islemi kuyruga at
    kuyruk.push(0);
    kuyruktaMi[0] = true;
    
    // Eger ilk islem 0. saniyede gelmediyse zamani ona esitle
    if (islemler[0].gelisZamani > 0) {
        anlikZaman = islemler[0].gelisZamani;
    }

    while (tamamlananSayisi < n) {
        if (kuyruk.empty()) {
            anlikZaman++;
            // Bosta gecen surede yeni gelen var mi bak
            for(int i=0; i<n; i++) {
                if(islemler[i].gelisZamani <= anlikZaman && !kuyruktaMi[i] && islemler[i].kalanZaman > 0) {
                    kuyruk.push(i);
                    kuyruktaMi[i] = true;
                }
            }
            continue;
        }

        int i = kuyruk.front();
        kuyruk.pop();

        // Ne kadar calisacak? (Quantum kadar mi yoksa bitmesine az mi kaldi?)
        int calismaSuresi;
        if (islemler[i].kalanZaman > quantum) {
            calismaSuresi = quantum;
        } else {
            calismaSuresi = islemler[i].kalanZaman;
        }
        
        // Islemi calistir (Zamani ilerlet)
        // Burasi onemli: islem calisirken baska islem gelebilir
        for (int k = 0; k < calismaSuresi; k++) {
            anlikZaman++;
            for (int j = 0; j < n; j++) {
                if (islemler[j].gelisZamani <= anlikZaman && !kuyruktaMi[j] && islemler[j].kalanZaman > 0) {
                    kuyruk.push(j);
                    kuyruktaMi[j] = true;
                }
            }
        }
        
        islemler[i].kalanZaman -= calismaSuresi;

        if (islemler[i].kalanZaman == 0) {
            tamamlananSayisi++;
            islemler[i].bitisZamani = anlikZaman;
            islemler[i].donusZamani = islemler[i].bitisZamani - islemler[i].gelisZamani;
            islemler[i].beklemeZamani = islemler[i].donusZamani - islemler[i].patlamaZamani;
        } else {
            // Bitmediyse tekrar kuyrugun sonuna ekle
            kuyruk.push(i);
        }
    }
    
    string baslik = "Round Robin (Quantum=" + to_string(quantum) + ")";
    tabloyuYazdir(islemler, baslik);
}

int main() {
    int n, quantum;
    cout << "Isletim Sistemleri Donem Projesi\n";
    cout << "Islem (Process) sayisini giriniz: ";
    cin >> n;

    vector<Islem> islemler(n);

    // Kullanicidan verileri aliyoruz 
    for (int i = 0; i < n; i++) {
        islemler[i].id = i + 1;
        cout << i + 1 << ". Islem icin Gelis Zamani (AT): ";
        cin >> islemler[i].gelisZamani;
        cout << i + 1 << ". Islem icin Patlama Zamani (BT): ";
        cin >> islemler[i].patlamaZamani;
        islemler[i].kalanZaman = islemler[i].patlamaZamani; // RR icin yedekle
    }

    cout << "\nRound Robin icin Time Quantum degerini giriniz: ";
    cin >> quantum;

    // SJF Calistir
    hesaplaSJF(islemler);

    // Round Robin Calistir
    // Islemlerin kopyasini gonderiyoruz ki orijinal veriler bozulmasin
    hesaplaRoundRobin(islemler, quantum);

    return 0;
}