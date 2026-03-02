#include <stdio.h>

int main() {
    int score;

    printf("Enter 0 or 1 to STOP\n");

    while (1) {
        printf("Enter the NFL score: ");
        fflush(stdout);  // Ensure prompt shows immediately
        scanf("%d", &score);

        if (score <= 1) {
            break;  // Exit if score is 0 or 1
        }

        printf("Possible combinations of scoring plays if a team’s score is %d:\n", score);

        // Scoring play values
        int TD2 = 8;  // TD + 2pt
        int TD1 = 7;  // TD + 1pt FG
        int TD = 6;   // TD only
        int FG = 3;   // Field goal
        int S = 2;    // Safety

        // Loop through all possible counts of TD+2, TD+FG, TD, FG, Safety
        for (int td2 = 0; td2 * TD2 <= score; td2++) {
            for (int td1 = 0; td2 * TD2 + td1 * TD1 <= score; td1++) {
                for (int td = 0; td2 * TD2 + td1 * TD1 + td * TD <= score; td++) {
                    for (int fg = 0; td2 * TD2 + td1 * TD1 + td * TD + fg * FG <= score; fg++) {
                        int remaining = score - (td2 * TD2 + td1 * TD1 + td * TD + fg * FG);
                        if (remaining % S == 0) {  // Remaining points must be divisible by 2
                            int safety = remaining / S;
                            printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n",
                                   td2, td1, td, fg, safety);
                        }
                    }
                }
            }
        }

        printf("\n");
    }

    return 0;
}