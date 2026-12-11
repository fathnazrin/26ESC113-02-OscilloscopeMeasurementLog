#include <stdio.h>

#define MAX 50

struct Measurement {
    int sno;
    char signalName[50];
    float vpp;
    float frequency;
};

int main() {
    struct Measurement m[MAX];
    int count = 0, choice, searchSno, found;
    float period, vrms;

    do {
        printf("\n===== OSCILLOSCOPE MEASUREMENT LOG =====\n");
        printf("1. Add Measurement\n");
        printf("2. View All Measurements\n");
        printf("3. Search Measurement by S.No.\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            if (count == MAX) {
                printf("Array is full. Cannot add more records.\n");
                break;
            }

            m[count].sno = count + 1;

            printf("Enter signal name: ");
            scanf(" %49[^\n]", m[count].signalName);

            printf("Enter Vpp (V): ");
            scanf("%f", &m[count].vpp);

            while (m[count].vpp <= 0) {
                printf("Invalid Vpp! Enter a value greater than 0: ");
                scanf("%f", &m[count].vpp);
            }

            printf("Enter frequency (Hz): ");
            scanf("%f", &m[count].frequency);

            while (m[count].frequency <= 0) {
                printf("Invalid frequency! Enter a value greater than 0: ");
                scanf("%f", &m[count].frequency);
            }

            count++;

            printf("Measurement added successfully.\n");
            break;

        case 2:
            if (count == 0) {
                printf("No measurements found.\n");
                break;
            }

            printf("\n%-5s %-15s %-9s %-12s %-12s %-12s\n",
                   "S.No.", "Signal Name", "Vpp(V)",
                   "Freq(Hz)", "Period(s)", "Vrms(V)");

            for (int i = 0; i < count; i++) {

                period = 1.0 / m[i].frequency;

                vrms = m[i].vpp / (2.0 * 1.41421356);

                printf("%-5d %-15s %-9.2f %-12.2f %-12.6f %-12.4f\n",
                       m[i].sno,
                       m[i].signalName,
                       m[i].vpp,
                       m[i].frequency,
                       period,
                       vrms);
            }
            break;

        case 3:
            printf("Enter S.No. to search: ");
            scanf("%d", &searchSno);

            found = 0;

            for (int i = 0; i < count; i++) {

                if (m[i].sno == searchSno) {

                    printf("\nMeasurement Found\n");

                    printf("S.No.       : %d\n", m[i].sno);
                    printf("Signal Name : %s\n", m[i].signalName);
                    printf("Vpp         : %.2f V\n", m[i].vpp);
                    printf("Frequency   : %.2f Hz\n", m[i].frequency);

                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Measurement not found.\n");
            }
            break;

        case 4:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 4);

    return 0;
}
