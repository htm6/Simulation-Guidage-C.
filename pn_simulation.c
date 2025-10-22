#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#define DT 0.01
#define MAX_TIME 30.0
#define N 4.0
#define HIT_DISTANCE 10.0


#define MISSILE_SPEED 500.0
#define TARGET_SPEED 250.0


typedef struct {
    double x, y;
} Vector2D;

typedef struct {
    Vector2D pos;
    Vector2D vel;
} GameObject;

int main() {

    GameObject target;
    GameObject missile;

    target.pos.x = 0.0;
    target.pos.y = 10000.0;
    target.vel.x = TARGET_SPEED;
    target.vel.y = 0.0;

    missile.pos.x = 0.0;
    missile.pos.y = 0.0;

    Vector2D rel_pos_init = {target.pos.x - missile.pos.x, target.pos.y - missile.pos.y};
    double initial_los_angle = atan2(rel_pos_init.y, rel_pos_init.x);
    missile.vel.x = MISSILE_SPEED * cos(initial_los_angle);
    missile.vel.y = MISSILE_SPEED * sin(initial_los_angle);

    FILE *fp = fopen("trajectory.csv", "w");
    if (fp == NULL) {
        printf("Erreur: Impossible d'ouvrir le fichier de sortie.\n");
        return 1;
    }
    fprintf(fp, "time,target_x,target_y,missile_x,missile_y\n");

    printf("Simulation démarrée... (N=%.1f, Vm=%.0f, Vt=%.0f)\n", N, MISSILE_SPEED, TARGET_SPEED);

    double t = 0.0;
    double R = HIT_DISTANCE + 1;

    for (t = 0.0; t < MAX_TIME; t += DT) {


        Vector2D rel_pos = {target.pos.x - missile.pos.x, target.pos.y - missile.pos.y};

        Vector2D rel_vel = {target.vel.x - missile.vel.x, target.vel.y - missile.vel.y};

        R = sqrt(rel_pos.x * rel_pos.x + rel_pos.y * rel_pos.y);

        if (R < HIT_DISTANCE) {
            printf("IMPACT! à t=%.2f s, distance=%.2f m\n", t, R);
            break;
        }

        double los_dot = (rel_pos.x * rel_vel.y - rel_pos.y * rel_vel.x) / (R * R);

        double Vc = -(rel_pos.x * rel_vel.x + rel_pos.y * rel_vel.y) / R;

        if (Vc < 0) {
            printf("CIBLE MANQUÉE. Vc < 0 à t=%.2f s, distance=%.2f m\n", t, R);
            break;
        }

        double ac = N * Vc * los_dot;


        double missile_heading = atan2(missile.vel.y, missile.vel.x);

        double ax = -ac * sin(missile_heading);
        double ay =  ac * cos(missile_heading);

        missile.vel.x += ax * DT;
        missile.vel.y += ay * DT;

        double current_speed = sqrt(missile.vel.x * missile.vel.x + missile.vel.y * missile.vel.y);
        missile.vel.x = (missile.vel.x / current_speed) * MISSILE_SPEED;
        missile.vel.y = (missile.vel.y / current_speed) * MISSILE_SPEED;

        missile.pos.x += missile.vel.x * DT;
        missile.pos.y += missile.vel.y * DT;

        target.pos.x += target.vel.x * DT;
        target.pos.y += target.vel.y * DT;

        fprintf(fp, "%.4f,%.2f,%.2f,%.2f,%.2f\n", t, target.pos.x, target.pos.y, missile.pos.x, missile.pos.y);
    }

    if (t >= MAX_TIME) {
        printf("SIMULATION TERMINÉE (MAX_TIME atteint). Distance finale = %.2f m\n", R);
    }

    fclose(fp);
    printf("Données enregistrées dans 'trajectory.csv'\n");
    return 0;
}

