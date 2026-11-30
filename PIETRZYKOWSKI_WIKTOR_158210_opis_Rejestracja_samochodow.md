# Temat 13 – Rejestracja samochodów

**Autor:** Wiktor Pietrzykowski, nr albumu: 158210
**Repozytorium:** (https://github.com/pietrzykowskiwiktor/SO-projekt-13-rejestracja-samochodow)

## 1. Opis zadania

W budynku urzędu miasta znajduje się wydział komunikacji, w którym rejestrowane są pojazdy różnych kategorii:

- **M** (M1–M3): pojazdy do przewozu osób,
- **N** (N1–N3): pojazdy ciężarowe i dostawcze,
- **L** (L1e–L7e): jednoślady, trzykołowce i czterokołowce,
- **O** (O1–O4): przyczepy i naczepy,
- **T, C, R**: ciągniki i przyczepy rolnicze.

Pojazdy niepodlegające rejestracji (rowery, hulajnogi elektryczne, UTO, pojazdy wolnobieżne, wozy konne, rowery wózkowe) są odsyłane przez urzędników.

### Urzędnicy i kolejki
- Obsługę prowadzi 7 urzędników: 3 od kategorii M oraz po jednym od L, N, O i TCR.
- Urzędnicy M mają wspólną kolejkę, pozostali urzędnicy mają kolejki indywidualne.
- Urzędnicy M przyjmują ok. 60% petentów, pozostali po ok. 10% (wartość losowa).
- Każdy urzędnik ma dzienny limit przyjęć: X1 dla każdego z trzech urzędników M, X2 dla N, X3 dla L, X4 dla O, X5 dla TCR.
- Każdy urzędnik co losowy czas Tp ma 10-minutową przerwę. Na przerwie może być jednocześnie tylko jeden z 7 urzędników.
- Urzędnik M kieruje ok. 40% swoich petentów do innego urzędnika (L, N, O, TCR), pobierając bilet i wręczając go petentowi. Jeśli docelowy urzędnik nie ma wolnych terminów, wpis trafia do raportu dziennego (id petenta, skierowanie do, kto wystawił).
- Urzędnik może skierować petenta do kasy (ok. 70%). Po opłaceniu petent wraca do tego samego urzędnika i podchodzi bez kolejki, po wyjściu obsługiwanego petenta.
- Petenci czekający w kolejce przy zamknięciu urzędu są przyjęci tego dnia, ale mogą być skierowani tylko do kasy.

### Zasady działania urzędu
- Urząd jest czynny w godzinach od Tp do Tk. Petenci przychodzą w losowych chwilach, także poza godzinami przyjęć.
- W budynku może być jednocześnie co najwyżej N petentów. Pozostali czekają przed wejściem.
- Przed wizytą u urzędnika petent pobiera bilet z systemu kolejkowego.
- Są 3 automaty biletowe, zawsze działa co najmniej jeden:
  - drugi uruchamia się, gdy w kolejce po bilet stoi więcej niż K petentów (K ≥ N/3), a zamyka się, gdy stoi mniej niż N/3,
  - trzeci uruchamia się, gdy w kolejkach stoi więcej niż 2K petentów, a zamyka się, gdy stoi mniej niż 2/3·N.
- Osoby VIP (np. policja, straż pożarna) wchodzą do stanowiska bez kolejki.
- Po wyczerpaniu limitu danego urzędnika nie można pobrać do niego biletu. Po wyczerpaniu limitów wszystkich urzędników petenci nie są wpuszczani do budynku.

### Polecenia dyrektora
- **Sygnał 1:** wskazany urzędnik obsługuje bieżącego petenta i kończy pracę przed zamknięciem urzędu. Dane nieprzyjętych petentów (id, skierowanie do, kto wystawił) są zapisywane w raporcie dziennym.
- **Sygnał 2:** wszyscy petenci natychmiast opuszczają budynek.

### Programy
Należy napisać procedury **Dyrektor**, **Rejestracja (biletomat)**, **Urzędnik** i **Petent**, symulujące działanie wydziału komunikacji. Raport z przebiegu symulacji (logi) jest zapisywany w pliku lub plikach tekstowych.

## 2. Opis testów

### Test 1 – limit osób w budynku
- **Warunki:** N = 3, 20 petentów przychodzi w krótkim czasie.
- **Oczekiwany wynik:** w budynku nigdy nie ma więcej niż 3 petentów. Pozostali czekają przed wejściem, a symulacja nie zawiesza się.

### Test 2 – wyczerpanie limitów przyjęć
- **Warunki:** X1 = X2 = X3 = X4 = X5 = 1, duża liczba petentów.
- **Oczekiwany wynik:** żaden urzędnik nie przyjmuje więcej osób niż jego limit. Po wyczerpaniu wszystkich limitów nowi petenci nie są wpuszczani. Symulacja kończy się bez zawieszenia.

### Test 3 – automaty biletowe
- **Warunki:** N = 30, K = 10, duży napływ petentów, a potem jego zatrzymanie.
- **Oczekiwany wynik:** drugi automat otwiera się, gdy w kolejce jest więcej niż 10 osób, i zamyka się poniżej 10. Trzeci otwiera się powyżej 20 i zamyka poniżej 20. Zawsze działa co najmniej jeden automat.

### Test 4 – skierowanie do innego urzędnika
- **Warunki:** urzędnik M kieruje petenta do urzędnika L, którego limit nie jest wyczerpany. Następnie drugi petent jest kierowany do L po wyczerpaniu jego limitu.
- **Oczekiwany wynik:** pierwszy petent zostaje przyjęty przez L. Drugi nie dostaje biletu, a jego skierowanie trafia do raportu dziennego.

### Test 5 – kasa
- **Warunki:** urzędnik kieruje petenta do kasy.
- **Oczekiwany wynik:** po opłaceniu petent wraca do tego samego urzędnika i jest obsłużony bez kolejki.

### Test 6 – przerwy urzędników
- **Warunki:** wszyscy 7 urzędników ma przerwy w losowych momentach.
- **Oczekiwany wynik:** w danej chwili na przerwie jest co najwyżej jeden urzędnik. Każdy z 7 urzędników ma przerwę co Tp.

### Test 7 – sygnał 1
- **Warunki:** sygnał wysłany do urzędnika, gdy czeka na niego kolejka.
- **Oczekiwany wynik:** urzędnik kończy obsługę bieżącego petenta i kończy pracę. Nieprzyjęci petenci trafiają do raportu dziennego, a pozostali urzędnicy działają dalej.

### Test 8 – sygnał 2 i sprzątanie zasobów
- **Warunki:** sygnał 2 wysłany przy zapełnionym budynku.
- **Oczekiwany wynik:** wszyscy petenci opuszczają budynek. Procesy kończą się bez zombie, a `ipcs` nie pokazuje zasobów symulacji.
