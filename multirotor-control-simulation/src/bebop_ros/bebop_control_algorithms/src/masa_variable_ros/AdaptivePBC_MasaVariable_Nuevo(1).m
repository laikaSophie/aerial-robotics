
clear
clc
close all

%% ========================================================================
% PARAMETROS FISICOS
%% ========================================================================

% Masa nominal para diseño
par.m = 5.0;

% Masa real variable de la planta
par.m1 = 5.0;
par.m2 = 6.5;
par.m3 = 5.0;

par.t_m1 = 10.0;
par.t_m2 = 20.0;

par.J = diag([0.06481, 0.08840, 0.06134]);

par.g = 9.81;

par.e3 = [0;0;1];

%% ========================================================================
% GANANCIAS TRASLACIONALES
%
% m e_ddot + Dv e_dot + Kp e = 0
%% ========================================================================

wn_pos = [1.8;1.8;2.2];

zeta_pos = [0.9;0.9;0.95];

par.Kp = diag(par.m*wn_pos.^2);

par.Dv = diag( ...
    2*par.m*zeta_pos.*wn_pos);

%% ========================================================================
% GANANCIAS ROTACIONALES
%% ========================================================================

wn_att = [7;7;5];

zeta_att = [0.9;0.9;0.9];

Jd = diag(par.J);

par.KR = diag(Jd.*wn_att.^2);

par.Dw = diag( ...
    2*Jd.*zeta_att.*wn_att);

%% ========================================================================
% PARTE ADAPTABLE
%% ========================================================================

par.use_adaptation = true;

par.gamma_m = 0.05;

par.c = 0.05;

%% ========================================================================
% TRAYECTORIA
%
% Se mantiene una trayectoria acotada.
%% ========================================================================

par.Rtraj = 2.0;

par.wtraj = 0.20;

par.Az = 0.50;

par.wz = 0.20;

%% ========================================================================
% SIMULACION
%% ========================================================================

dt = 0.001;

Tf = 40;

t = 0:dt:Tf;

N = length(t);

%% ========================================================================
% ESTADO INICIAL
%% ========================================================================

[pd0,vd0,ad0] = ...
    reference_trajectory(0,par);

p0 = pd0;

v0 = vd0;

q0 = [1;0;0;0];

omega0 = [0;0;0];

if par.use_adaptation

    mhat0 = 4.5;

else

    mhat0 = par.m;

end

%% ========================================================================
% VECTOR DE ESTADO
%
% x =
%
% [ p
%   v
%   q
%   omega
%   mhat ]
%
%% ========================================================================

x0 = [ ...
    p0
    v0
    q0
    omega0
    mhat0 ];

nx = 14;

X = zeros(nx,N);

X(:,1) = x0;

%% ========================================================================
% RUNGE-KUTTA 4
%% ========================================================================

for k = 1:N-1

    tk = t(k);

    xk = X(:,k);

    % K1
    k1 = dynamics(tk,xk,par);

    % K2
    x2 = xk + dt*k1/2;

    x2(7:10) = ...
        x2(7:10)/norm(x2(7:10));

    k2 = dynamics( ...
        tk+dt/2,x2,par);

    % K3
    x3 = xk + dt*k2/2;

    x3(7:10) = ...
        x3(7:10)/norm(x3(7:10));

    k3 = dynamics( ...
        tk+dt/2,x3,par);

    % K4
    x4 = xk + dt*k3;

    x4(7:10) = ...
        x4(7:10)/norm(x4(7:10));

    k4 = dynamics( ...
        tk+dt,x4,par);

    % Actualizacion
    X(:,k+1) = ...
        xk ...
        +dt/6*( ...
        k1 ...
        +2*k2 ...
        +2*k3 ...
        +k4);

    % Normalizacion
    X(7:10,k+1) = ...
        X(7:10,k+1) ...
        /norm(X(7:10,k+1));

end

%% ========================================================================
% VARIABLES
%% ========================================================================

P = X(1:3,:);

V = X(4:6,:);

Q = X(7:10,:);

W = X(11:13,:);

Mhat = X(14,:);

%% ========================================================================
% PREALOCACION
%% ========================================================================

Pd = zeros(3,N);

Vd = zeros(3,N);

Ad = zeros(3,N);

Euler = zeros(3,N);

Euler_d = zeros(3,N);

Ep = zeros(3,N);

Ev = zeros(3,N);

Eqv = zeros(3,N);

Ew = zeros(3,N);

Tcmd = zeros(1,N);

Tau = zeros(3,N);

Mtilde = zeros(1,N);

%% ========================================================================
% RECALCULAR CONTROL PARA GRAFICAS
%% ========================================================================

for k = 1:N

    tk = t(k);

    xk = X(:,k);

    [~,ctrl] = ...
        dynamics(tk,xk,par);

    [ ...
        Pd(:,k), ...
        Vd(:,k), ...
        Ad(:,k)] = ...
        reference_trajectory(tk,par);

    q = xk(7:10);

    q = q/norm(q);

    R = quat2rot_custom(q);

    Euler(:,k) = ...
        rot2euler_custom(R);

    Euler_d(:,k) = ...
        rot2euler_custom(ctrl.Rd);

    Ep(:,k) = ctrl.ep;

    Ev(:,k) = ctrl.ev;

    Eqv(:,k) = ctrl.qev;

    Ew(:,k) = ctrl.eomega;

    Tcmd(k) = ctrl.T;

    Tau(:,k) = ctrl.tau;

    mtrue_k = true_mass(tk,par);

    Mtilde(k) = ...
        Mhat(k)-mtrue_k;

end

Euler = Euler*180/pi;

Euler_d = Euler_d*180/pi;

%% ========================================================================
% POSICION
%% ========================================================================

figure

subplot(3,1,1)

plot(t,Pd(1,:),'--','LineWidth',1.4)
hold on
plot(t,P(1,:),'LineWidth',1.4)

xline(par.t_m1,'--')
xline(par.t_m2,'--')

grid on
ylabel('x [m]')
legend('Deseada','Real')

title('Seguimiento de posicion')

subplot(3,1,2)

plot(t,Pd(2,:),'--','LineWidth',1.4)
hold on
plot(t,P(2,:),'LineWidth',1.4)

xline(par.t_m1,'--')
xline(par.t_m2,'--')

grid on
ylabel('y [m]')
legend('Deseada','Real')

subplot(3,1,3)

plot(t,Pd(3,:),'--','LineWidth',1.4)
hold on
plot(t,P(3,:),'LineWidth',1.4)

xline(par.t_m1,'--')
xline(par.t_m2,'--')

grid on
ylabel('z [m]')
xlabel('Tiempo [s]')
legend('Deseada','Real')

%% ========================================================================
% MASA REAL VARIABLE
%% ========================================================================

function m = true_mass(t,par)

    if t < par.t_m1
        m = par.m1;
    elseif t < par.t_m2
        m = par.m2;
    else
        m = par.m3;
    end

end

%% ========================================================================
% TRAYECTORIA
%% ========================================================================

figure

plot3( ...
    Pd(1,:), ...
    Pd(2,:), ...
    Pd(3,:), ...
    '--', ...
    'LineWidth',1.5)

hold on

plot3( ...
    P(1,:), ...
    P(2,:), ...
    P(3,:), ...
    'LineWidth',1.5)

grid on

axis equal

xlabel('x [m]')
ylabel('y [m]')
zlabel('z [m]')

title('Trayectoria')

legend('Deseada','Real')

view(45,25)

%% ========================================================================
% ORIENTACION
%% ========================================================================

figure

subplot(3,1,1)

plot(t,Euler_d(1,:),'--','LineWidth',1.4)
hold on
plot(t,Euler(1,:),'LineWidth',1.4)

xline(par.t_m1,'--')
xline(par.t_m2,'--')

grid on
ylabel('\phi [deg]')
legend('Deseada','Real')

title('Orientacion')

subplot(3,1,2)

plot(t,Euler_d(2,:),'--','LineWidth',1.4)
hold on
plot(t,Euler(2,:),'LineWidth',1.4)

xline(par.t_m1,'--')
xline(par.t_m2,'--')

grid on
ylabel('\theta [deg]')
legend('Deseada','Real')

subplot(3,1,3)

plot(t,Euler_d(3,:),'--','LineWidth',1.4)
hold on
plot(t,Euler(3,:),'LineWidth',1.4)

xline(par.t_m1,'--')
xline(par.t_m2,'--')

grid on
ylabel('\psi [deg]')
xlabel('Tiempo [s]')
legend('Deseada','Real')

%% ========================================================================
% EMPUJE Y TORQUES
%% ========================================================================

figure

subplot(2,1,1)

plot(t,Tcmd,'LineWidth',1.4)

grid on

ylabel('T [N]')

title('Empuje')

subplot(2,1,2)

plot(t,Tau(1,:),'LineWidth',1.3)
hold on
plot(t,Tau(2,:),'LineWidth',1.3)
plot(t,Tau(3,:),'LineWidth',1.3)

grid on

xlabel('Tiempo [s]')
ylabel('\tau [Nm]')

legend('\tau_x','\tau_y','\tau_z')

%% ========================================================================
% ERRORES
%% ========================================================================

figure

subplot(2,1,1)

plot( ...
    t, ...
    vecnorm(Ep), ...
    'LineWidth',1.4)

hold on

plot( ...
    t, ...
    vecnorm(Ev), ...
    'LineWidth',1.4)

grid on

ylabel('Error')

legend( ...
    '||e_p||', ...
    '||e_v||')

title('Errores traslacionales')

subplot(2,1,2)

plot( ...
    t, ...
    vecnorm(Eqv), ...
    'LineWidth',1.4)

hold on

plot( ...
    t, ...
    vecnorm(Ew), ...
    'LineWidth',1.4)

grid on

xlabel('Tiempo [s]')

ylabel('Error')

legend( ...
    '||q_{ev}||', ...
    '||e_\omega||')

title('Errores rotacionales')

%% ========================================================================
% RESUMEN NUMERICO
%% ========================================================================

fprintf('\n====================================================\n');
fprintf('ADAPTIVE-PBC: MASA VARIABLE\n');
fprintf('====================================================\n');
fprintf('Masa real: %.2f -> %.2f -> %.2f kg\n',par.m1,par.m2,par.m3);
fprintf('Cambios: t = %.2f s y %.2f s\n',par.t_m1,par.t_m2);
fprintf('mhat inicial = %.6f kg\n',Mhat(1));
fprintf('mhat final   = %.6f kg\n',Mhat(end));
fprintf('mtilde final = %.6e kg\n',Mtilde(end));
fprintf('||ep|| final  = %.6e m\n',norm(Ep(:,end)));
fprintf('||ev|| final  = %.6e m/s\n',norm(Ev(:,end)));
fprintf('||qev|| final = %.6e\n',norm(Eqv(:,end)));
fprintf('||ew|| final  = %.6e rad/s\n',norm(Ew(:,end)));
fprintf('====================================================\n\n');

%% ========================================================================
% MASA
%% ========================================================================

Mtrue = zeros(size(t));

for k = 1:N
    Mtrue(k) = true_mass(t(k),par);
end

figure

plot(t,Mhat,'LineWidth',1.5)
hold on

stairs(t,Mtrue,'--','LineWidth',1.4)

xline(par.t_m1,'--')
xline(par.t_m2,'--')

grid on
xlabel('Tiempo [s]')
ylabel('Masa [kg]')
legend('\hat m','m real','Location','best')
title('Masa estimada y masa real')

%% ========================================================================
% ERROR DE MASA
%% ========================================================================

figure

plot(t,Mtilde,'LineWidth',1.5)
grid on
xlabel('Tiempo [s]')
ylabel('\tilde m, [kg]')
title('Error de masa')

%% ========================================================================
% DINAMICA
%% ========================================================================

function [dx,ctrl] = dynamics(t,x,par)

%% Estados

p = x(1:3);

v = x(4:6);

q = x(7:10);

omega = x(11:13);

mhat = x(14);

    % Masa real de la planta
    mtrue = true_mass(t,par);

q = q/norm(q);

R = quat2rot_custom(q);

%% Referencia

[pd,vd,ad] = ...
    reference_trajectory(t,par);

%% Errores

ep = p-pd;

ev = v-vd;

%% Fuerza virtual

a_ref = ...
    ad + par.g*par.e3;

Fd = ...
    mhat*a_ref ...
    -par.Kp*ep ...
    -par.Dv*ev;

%% Rotacion deseada

Rd = ...
    desired_rotation_from_force(Fd);

qd = ...
    rot2quat_custom(Rd);

%% ------------------------------------------------------------------------
% VELOCIDAD ANGULAR DESEADA
%
% Se calcula Rd_dot mediante una derivada numerica sobre la trayectoria
% instantanea del sistema, no manteniendo p y v congelados.
%% ------------------------------------------------------------------------

h = 1e-4;

% Estimacion local de la aceleracion actual

b3 = R*par.e3;

Ttemp = max(Fd'*b3,0);

v_dot_now = ...
    (Ttemp*b3 ...
    -par.m*par.g*par.e3)/par.m;

% Estados adelantados y atrasados

pp = p + h*v;

vp = v + h*v_dot_now;

pm = p - h*v;

vm = v - h*v_dot_now;

% Rd(t+h)

[pdp,vdp,adp] = ...
    reference_trajectory(t+h,par);

epp = pp-pdp;

evp = vp-vdp;

Fdp = ...
    mhat*(adp+par.g*par.e3) ...
    -par.Kp*epp ...
    -par.Dv*evp;

Rdp = ...
    desired_rotation_from_force(Fdp);

% Rd(t-h)

[pdm,vdm,adm] = ...
    reference_trajectory(t-h,par);

epm = pm-pdm;

evm = vm-vdm;

Fdm = ...
    mhat*(adm+par.g*par.e3) ...
    -par.Kp*epm ...
    -par.Dv*evm;

Rdm = ...
    desired_rotation_from_force(Fdm);

%% Rd_dot

Rd_dot = ...
    (Rdp-Rdm)/(2*h);

%% Omega_d en el marco deseado

Omega_hat = ...
    Rd'*Rd_dot;

Omega_hat = ...
    0.5*(Omega_hat-Omega_hat');

Omega_d = [ ...
    Omega_hat(3,2)
    Omega_hat(1,3)
    Omega_hat(2,1) ];

%% Calculo numerico de Omega_d_dot

% Derivada temporal simple de Omega_d

Omega_d_dot = zeros(3,1);

% Se utiliza una aproximacion consistente
% basada en la evolucion local de Rd.

Omega_hat_p = ...
    Rdp'*((Rdp-Rd)/h);

Omega_hat_p = ...
    0.5*(Omega_hat_p-Omega_hat_p');

Omega_p = [ ...
    Omega_hat_p(3,2)
    Omega_hat_p(1,3)
    Omega_hat_p(2,1) ];

Omega_hat_m = ...
    Rdm'*((Rd-Rdm)/h);

Omega_hat_m = ...
    0.5*(Omega_hat_m-Omega_hat_m');

Omega_m = [ ...
    Omega_hat_m(3,2)
    Omega_hat_m(1,3)
    Omega_hat_m(2,1) ];

Omega_d_dot = ...
    (Omega_p-Omega_m)/(2*h);

%% ------------------------------------------------------------------------
% omega_d EXPRESADA EN EL BODY FRAME ACTUAL
%% ------------------------------------------------------------------------

C = R'*Rd;

omega_d = ...
    C*Omega_d;

%% ------------------------------------------------------------------------
% DERIVADA DE omega_d
%% ------------------------------------------------------------------------

omega_d_dot = ...
    -cross(omega,omega_d) ...
    +C*Omega_d_dot;

%% Error cuaternional

qe = ...
    quatmultiply_custom( ...
    quatconj_custom(q),qd);

qe = qe/norm(qe);

if qe(1)<0

    qe = -qe;

end

qev = qe(2:4);

%% Error angular

eomega = ...
    omega-omega_d;

%% Empuje

T = Fd'*b3;

T = max(T,0);

%% Torque

tau = ...
    cross(omega,par.J*omega) ...
    +par.J*omega_d_dot ...
    +par.KR*qev ...
    -par.Dw*eomega;

%% Adaptacion

if par.use_adaptation

    mhat_dot = ...
        -par.gamma_m ...
        *(ev+par.c*ep)' ...
        *a_ref;

else

    mhat_dot = 0;

end

%% Dinamica traslacional

p_dot = v;

v_dot = ...
        (T*b3 ...
        -mtrue*par.g*par.e3)/mtrue;

%% Dinamica rotacional

omega_dot = ...
    par.J\( ...
    tau ...
    -cross(omega,par.J*omega));

%% Cinematica cuaternional

q0 = q(1);

qv = q(2:4);

Qmat = [ ...
    -qv'
    q0*eye(3)+skew_custom(qv) ];

q_dot = ...
    0.5*Qmat*omega;

%% Estado

dx = [ ...
    p_dot
    v_dot
    q_dot
    omega_dot
    mhat_dot ];

%% Control para graficas

ctrl.ep = ep;

ctrl.ev = ev;

ctrl.qev = qev;

ctrl.eomega = eomega;

ctrl.T = T;

ctrl.tau = tau;

ctrl.Rd = Rd;

end

%% ========================================================================
% TRAYECTORIA
%% ========================================================================

function [pd,vd,ad] = ...
    reference_trajectory(t,par)

R = par.Rtraj;

w = par.wtraj;

Az = par.Az;

wz = par.wz;

pd = [ ...
    R*(cos(w*t)-1)
    R*sin(w*t)
    Az*sin(wz*t) ];

vd = [ ...
    -R*w*sin(w*t)
     R*w*cos(w*t)
     Az*wz*cos(wz*t) ];

ad = [ ...
    -R*w^2*cos(w*t)
    -R*w^2*sin(w*t)
    -Az*wz^2*sin(wz*t) ];

end

%% ========================================================================
% ROTACION DESEADA
%% ========================================================================

function Rd = desired_rotation_from_force(Fd)

b3d = ...
    Fd/max(norm(Fd),1e-10);

psi_d = 0;

b1c = [ ...
    cos(psi_d)
    sin(psi_d)
    0 ];

b2d = ...
    cross(b3d,b1c);

if norm(b2d)<1e-8

    b1c = [0;1;0];

    b2d = ...
        cross(b3d,b1c);

end

b2d = ...
    b2d/norm(b2d);

b1d = ...
    cross(b2d,b3d);

b1d = ...
    b1d/norm(b1d);

Rd = [b1d b2d b3d];

end

%% ========================================================================
% SKEW
%% ========================================================================

function S = skew_custom(x)

S = [ ...
     0     -x(3)   x(2)
     x(3)   0     -x(1)
    -x(2)   x(1)   0 ];

end

%% ========================================================================
% CUATERNION A ROTACION
%% ========================================================================

function R = quat2rot_custom(q)

q = q/norm(q);

q0 = q(1);

q1 = q(2);

q2 = q(3);

q3 = q(4);

R = [ ...
1-2*(q2^2+q3^2), ...
2*(q1*q2-q0*q3), ...
2*(q1*q3+q0*q2);

2*(q1*q2+q0*q3), ...
1-2*(q1^2+q3^2), ...
2*(q2*q3-q0*q1);

2*(q1*q3-q0*q2), ...
2*(q2*q3+q0*q1), ...
1-2*(q1^2+q2^2) ];

end

%% ========================================================================
% ROTACION A CUATERNION
%% ========================================================================

function q = rot2quat_custom(R)

tr = trace(R);

if tr>0

    s = sqrt(tr+1)*2;

    q0 = 0.25*s;

    q1 = (R(3,2)-R(2,3))/s;

    q2 = (R(1,3)-R(3,1))/s;

    q3 = (R(2,1)-R(1,2))/s;

elseif R(1,1)>R(2,2) && ...
       R(1,1)>R(3,3)

    s = sqrt( ...
        1+R(1,1)-R(2,2)-R(3,3))*2;

    q0 = (R(3,2)-R(2,3))/s;

    q1 = 0.25*s;

    q2 = (R(1,2)+R(2,1))/s;

    q3 = (R(1,3)+R(3,1))/s;

elseif R(2,2)>R(3,3)

    s = sqrt( ...
        1-R(1,1)+R(2,2)-R(3,3))*2;

    q0 = (R(1,3)-R(3,1))/s;

    q1 = (R(1,2)+R(2,1))/s;

    q2 = 0.25*s;

    q3 = (R(2,3)+R(3,2))/s;

else

    s = sqrt( ...
        1-R(1,1)-R(2,2)+R(3,3))*2;

    q0 = (R(2,1)-R(1,2))/s;

    q1 = (R(1,3)+R(3,1))/s;

    q2 = (R(2,3)+R(3,2))/s;

    q3 = 0.25*s;

end

q = [q0;q1;q2;q3];

q = q/norm(q);

end

%% ========================================================================
% CONJUGADO
%% ========================================================================

function qc = quatconj_custom(q)

q = q/norm(q);

qc = [q(1);-q(2:4)];

end

%% ========================================================================
% PRODUCTO CUATERNIONAL
%% ========================================================================

function q = quatmultiply_custom(q1,q2)

q10 = q1(1);

q1v = q1(2:4);

q20 = q2(1);

q2v = q2(2:4);

q0 = ...
    q10*q20-q1v'*q2v;

qv = ...
    q10*q2v ...
    +q20*q1v ...
    +cross(q1v,q2v);

q = [q0;qv];

q = q/norm(q);

end

%% ========================================================================
% ROTACION A ANGULOS DE EULER
%
% ZYX
%% ========================================================================

function eul = rot2euler_custom(R)

roll = ...
    atan2(R(3,2),R(3,3));

pitch = ...
    asin(max(-1,min(1,-R(3,1))));

yaw = ...
    atan2(R(2,1),R(1,1));

eul = [roll;pitch;yaw];

end

