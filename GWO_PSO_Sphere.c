#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define DIM 5            // Số chiều của hàm tối ưu
#define N_WOLVES 15      // Số lượng sói (population size)
#define MAX_ITER 100     // Số vòng lặp tối ưu
#define LB -10           // Cận dưới biến
#define UB 10            // Cận trên biến

//------------------ Hàm mục tiêu: Sphere Function --------------------
double objective(double x[DIM]) {
    double sum = 0;
    for(int i = 0; i < DIM; i++)
        sum += x[i] * x[i];
    return sum;
}

//------------------- Hàm random trong [min, max] ---------------------
double rand_double(double min, double max) {
    return min + ((double) rand() / RAND_MAX) * (max - min);
}

//------------------- Main Hybrid GWO–PSO Algorithm -------------------
int main() {
    srand(time(NULL));

    double X[N_WOLVES][DIM];     // Vị trí các con sói
    double V[N_WOLVES][DIM];     // Vận tốc (phần PSO)
    double fitness[N_WOLVES];

    double Alpha[DIM], Beta[DIM], Delta[DIM];
    double Alpha_score = 1e9, Beta_score = 1e9, Delta_score = 1e9;

    //-------- 1. Khởi tạo quần thể & vận tốc ban đầu -------
    for(int i = 0; i < N_WOLVES; i++) {
        for(int j = 0; j < DIM; j++) {
            X[i][j] = rand_double(LB, UB);
            V[i][j] = rand_double(-1, 1);
        }
        fitness[i] = objective(X[i]);
    }

    //-------- 2. Tìm Alpha, Beta, Delta ban đầu -----------
    for(int i = 0; i < N_WOLVES; i++) {
        double f = fitness[i];
        if(f < Alpha_score) {
            Delta_score = Beta_score;
            for(int j = 0; j < DIM; j++) Delta[j] = Beta[j];

            Beta_score = Alpha_score;
            for(int j = 0; j < DIM; j++) Beta[j] = Alpha[j];

            Alpha_score = f;
            for(int j = 0; j < DIM; j++) Alpha[j] = X[i][j];
        }
        else if(f < Beta_score) {
            Delta_score = Beta_score;
            for(int j = 0; j < DIM; j++) Delta[j] = Beta[j];

            Beta_score = f;
            for(int j = 0; j < DIM; j++) Beta[j] = X[i][j];
        }
        else if(f < Delta_score) {
            Delta_score = f;
            for(int j = 0; j < DIM; j++) Delta[j] = X[i][j];
        }
    }

    //-------- 3. Bắt đầu tối ưu ---------------------------
    double a;  // Tham số điều khiển của GWO
    for(int iter = 0; iter < MAX_ITER; iter++) {
        a = 2 - iter * (2.0 / MAX_ITER);

        for(int i = 0; i < N_WOLVES; i++) {
            for(int j = 0; j < DIM; j++) {
                double r1 = (double)rand() / RAND_MAX;
                double r2 = (double)rand() / RAND_MAX;
                double A1 = 2 * a * r1 - a;
                double C1 = 2 * r2;

                double D_alpha = fabs(C1 * Alpha[j] - X[i][j]);
                double X1 = Alpha[j] - A1 * D_alpha;

                r1 = (double)rand() / RAND_MAX; r2 = (double)rand() / RAND_MAX;
                double A2 = 2 * a * r1 - a;
                double C2 = 2 * r2;
                double D_beta = fabs(C2 * Beta[j] - X[i][j]);
                double X2 = Beta[j] - A2 * D_beta;

                r1 = (double)rand() / RAND_MAX; r2 = (double)rand() / RAND_MAX;
                double A3 = 2 * a * r1 - a;
                double C3 = 2 * r2;
                double D_delta = fabs(C3 * Delta[j] - X[i][j]);
                double X3 = Delta[j] - A3 * D_delta;

                //------ Thành phần PSO -------
                double w = 0.5;   // inertia weight
                double c1 = 1.5;  // local influence
                double c2 = 1.5;  // leader influence

                V[i][j] = w * V[i][j] 
                        + c1 * r1 * (Alpha[j] - X[i][j])
                        + c2 * r2 * (Beta[j]  - X[i][j]);

                double Xpso = X[i][j] + V[i][j];

                //------ Lai Hybrid -------
                X[i][j] = 0.5 * ((X1 + X2 + X3) / 3) + 0.5 * Xpso;

                // Giữ trong phạm vi
                if(X[i][j] < LB) X[i][j] = LB;
                if(X[i][j] > UB) X[i][j] = UB;
            }

            fitness[i] = objective(X[i]);

            if(fitness[i] < Alpha_score) {
                Delta_score = Beta_score;
                for(int j = 0; j < DIM; j++) Delta[j] = Beta[j];

                Beta_score = Alpha_score;
                for(int j = 0; j < DIM; j++) Beta[j] = Alpha[j];

                Alpha_score = fitness[i];
                for(int j = 0; j < DIM; j++) Alpha[j] = X[i][j];
            }
            else if(fitness[i] < Beta_score) {
                Delta_score = Beta_score;
                for(int j = 0; j < DIM; j++) Delta[j] = Beta[j];

                Beta_score = fitness[i];
                for(int j = 0; j < DIM; j++) Beta[j] = X[i][j];
            }
            else if(fitness[i] < Delta_score) {
                Delta_score = fitness[i];
                for(int j = 0; j < DIM; j++) Delta[j] = X[i][j];
            }
        }

        printf("Iter %d | Best fitness = %.8f\n", iter+1, Alpha_score);
    }

    printf("\nBest Solution Found:\n");
    for(int j = 0; j < DIM; j++) printf("%.6f ", Alpha[j]);
    printf("\nFitness = %.8f\n", Alpha_score);

    return 0;
}
