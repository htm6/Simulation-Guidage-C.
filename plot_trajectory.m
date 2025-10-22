% Script MATLAB pour visualiser les résultats de la simulation C

clear; clc; close all;

try
    data = readtable('trajectory.csv');
catch
    error("Erreur: Fichier 'trajectory.csv' introuvable. Avez-vous exécuté le programme C d'abord ?");
end

% 2. Tracer les trajectoires
figure; 
hold on; 

plot(data.target_x, data.target_y, 'r--', 'LineWidth', 2);

plot(data.missile_x, data.missile_y, 'b-', 'LineWidth', 2);

plot(data.target_x(1), data.target_y(1), 'ro', 'MarkerFaceColor', 'r', 'MarkerSize', 10);
plot(data.missile_x(1), data.missile_y(1), 'bo', 'MarkerFaceColor', 'b', 'MarkerSize', 10);

plot(data.target_x(end), data.target_y(end), 'rx', 'MarkerSize', 12, 'LineWidth', 3);
plot(data.missile_x(end), data.missile_y(end), 'bx', 'MarkerSize', 12, 'LineWidth', 3);

title('Simulation de Navigation Proportionnelle (2D)');
xlabel('Position X (mètres)');
ylabel('Position Y (mètres)');
legend('Cible', 'Intercepteur', 'Début Cible', 'Début Intercepteur', 'Fin Cible', 'Fin Intercepteur');
grid on;       % Affiche une grille
axis equal;    % Garantit que les échelles X et Y sont identiques (très important !)
hold off;

disp("Graphique généré.");