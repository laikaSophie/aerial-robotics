function [T, tau] = control_geometrico(t, p, v, q, w, use_case_B) %#codegen
% Parametros ajustados al Bebop de Gazebo (1.0 kg)
g = 9.81;
m0 = 1.0;
m1 = 1.2;
t_mass = 8.0;
mass_smooth = 0.25;
J0 = diag([0.06481 0.08840 0.06134]);

Kp = diag([5.0 5.0 15.0]);
Kv = diag([4.0 4.0 8.0]);
KR = diag([3.1757 4.3316 1.5335]);
KW = diag([0.8166 1.1138 0.5521]);

Tmin = 0.0;
Tmax = 2.8 * m1 * g;
tau_max = [1.5; 1.5; 0.8];
yaw_des = 0.0;

% Normalizacion y matriz de rotacion
q = q / max(norm(q), 1e-9);
qw = q(1); qx = q(2); qy = q(3); qz = q(4);
R = [1 - 2*(qy^2 + qz^2),   2*(qx*qy - qz*qw),     2*(qx*qz + qy*qw);
    2*(qx*qy + qz*qw),       1 - 2*(qx^2 + qz^2), 2*(qy*qz - qx*qw);
    2*(qx*qz - qy*qw),       2*(qy*qz + qx*qw),     1 - 2*(qx^2 + qy^2)];

% Trayectoria suave: despegue a 1.0 m y luego circulo
if t < 3.0
    pd = [0.0; 0.0; min(1.0, 0.4 * t)];
    vd = [0.0; 0.0; 0.4];
    ad = [0.0; 0.0; 0.0];
else
    ts = t - 3.0;
    wt = 0.35; r = 1.2;
    pd = [r * sin(wt * ts); r * (1 - cos(wt * ts)); 1.0];
    vd = [r * wt * cos(wt * ts); r * wt * sin(wt * ts); 0.0];
    ad = [-r * wt^2 * sin(wt * ts); r * wt^2 * cos(wt * ts); 0.0];
end

% Masa e inercia variables
s = 0.5 * (1 + tanh((t - t_mass) / mass_smooth));
m = m0 + (m1 - m0) * s;
J = J0 * (m / m0);

% Fuerza deseada
ep = p - pd;
ev = v - vd;
Fd = m * (ad + [0; 0; g] - Kp * ep - Kv * ev);

% Actitud deseada Rd
norm_Fd = norm(Fd);
if norm_Fd < 1e-6
    b3d = [0; 0; 1];
else
    b3d = Fd / norm_Fd;
end
b1c = [cos(yaw_des); sin(yaw_des); 0];
b2d_raw = cross(b3d, b1c);
if norm(b2d_raw) < 1e-6
    b2d = [0; 1; 0];
else
    b2d = b2d_raw / norm(b2d_raw);
end
b1d = cross(b2d, b3d);
Rd = [b1d, b2d, b3d];

% Empuje colectivo T (Caso B vs Caso A)
if use_case_B
    T = dot(Fd, R * [0; 0; 1]);
else
    T = Fd(3);
end
T = min(max(T, Tmin), Tmax);

% Error geometrico SO(3) y momentos tau
S_err = Rd' * R - R' * Rd;
eR = 0.5 * [S_err(3, 2); S_err(1, 3); S_err(2, 1)];
tau = -KR * eR - KW * w + cross(w, J * w);
tau = max(min(tau, tau_max), -tau_max);
end
