clear; clc; close all;

stepTime = 1000;
swing_end_ms = 500;
t_ms = 0:5:stepTime;
N = length(t_ms);

bez = @(u, p0, p1, p2, p3) ...
  ((1-u).^3)*p0 + 3*((1-u).^2).*u*p1 + 3*(1-u).*(u.^2)*p2 + (u.^3)*p3;
lerp = @(u, a, b) a + (b - a) * u;

% --- 1. OLD GAIT ---
P0x_old = 50;  P1x_old = 15;  P2x_old = -5;  P3x_old = -40;
P0z_old = 160; P1z_old = 110; P2z_old = 110; P3z_old = 160;

% --- 2. NEW GAIT ---
% P1z = P2z = 93.33 -> the top of the curve is exactly 110 mm
% P1x = 80, P2x = -70 -> smooth speed transition C1 wirhout sharp "V"  X(t)
P0x_new = 50;  P1x_new = 80;    P2x_new = -70;   P3x_new = -40;
P0z_new = 160; P1z_new = 93.33; P2z_new = 93.33; P3z_new = 160;

x_old = zeros(1, N); z_old = zeros(1, N);
x_new = zeros(1, N); z_new = zeros(1, N);
is_swing = false(1, N);

for i = 1:N
  tm = t_ms(i);
  if tm <= swing_end_ms
    u = tm / swing_end_ms;
    x_old(i) = bez(u, P0x_old, P1x_old, P2x_old, P3x_old);
    z_old(i) = bez(u, P0z_old, P1z_old, P2z_old, P3z_old);

    x_new(i) = bez(u, P0x_new, P1x_new, P2x_new, P3x_new);
    z_new(i) = bez(u, P0z_new, P1z_new, P2z_new, P3z_new);
    is_swing(i) = true;
  else
    v = (tm - swing_end_ms) / (stepTime - swing_end_ms);
    x_old(i) = lerp(v, -40, 50);
    z_old(i) = 160;

    x_new(i) = lerp(v, -40, 50);
    z_new(i) = 160;
    is_swing(i) = false;
  endif
endfor

% --- SIDE BY SIDE ---
figure('Position', [50, 80, 1250, 750]);

% Left Up: Old X-Z
subplot(2, 2, 1);
plot(x_old(is_swing), z_old(is_swing), '-b', 'LineWidth', 2); hold on;
plot(x_old(~is_swing), z_old(~is_swing), '--r', 'LineWidth', 1.8);
plot([P0x_old P1x_old P2x_old P3x_old], [P0z_old P1z_old P2z_old P3z_old], 'ko--', 'MarkerFaceColor', 'y');
set(gca, 'YDir', 'reverse'); grid on; axis equal;
ylim([85 170]); xlim([-85 95]);
title('OLD: Path X-Z (peak only ~122 mm)');
xlabel('X [mm]'); ylabel('Z [mm]');

% Right Up: New X-Z
subplot(2, 2, 2);
plot(x_new(is_swing), z_new(is_swing), '-b', 'LineWidth', 2.2); hold on;
plot(x_new(~is_swing), z_new(~is_swing), '--r', 'LineWidth', 1.8);
plot([P0x_new P1x_new P2x_new P3x_new], [P0z_new P1z_new P2z_new P3z_new], 'ko--', 'MarkerFaceColor', 'g');
set(gca, 'YDir', 'reverse'); grid on; axis equal;
ylim([85 170]); xlim([-85 95]);
title('NEW: Path X-Z (exact peak 110 mm)');
xlabel('X [mm]'); ylabel('Z [mm]');

% Left Down: Old one timing
subplot(2, 2, 3);
plot(t_ms, x_old, '-b', 'LineWidth', 2); hold on;
plot(t_ms, z_old, '-g', 'LineWidth', 2);
plot([swing_end_ms swing_end_ms], [-80 200], 'k:');
grid on; ylim([-80 180]);
title('OLD in time: sharp "V" cut in X(t)');
xlabel('Time [ms]'); ylabel('Position [mm]');
legend('X(t)', 'Z(t)', 'Location', 'best');

% Right Down: New one timing
subplot(2, 2, 4);
plot(t_ms, x_new, '-b', 'LineWidth', 2); hold on;
plot(t_ms, z_new, '-g', 'LineWidth', 2);
plot([swing_end_ms swing_end_ms], [-80 200], 'k:');
grid on; ylim([-80 180]);
title('NEW in time: smooth curvature');
xlabel('Time [ms]'); ylabel('Position [mm]');
legend('X(t)', 'Z(t)', 'Location', 'best');
set(gcf, 'PaperPositionMode', 'auto'); 
print('gait_comparison.png', '-dpng', '-r150');