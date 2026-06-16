#======MODULES=======
import matplotlib.pyplot as plt
import math
#=====PARAMETRES=====
a = 1
b = 1
g = 1
d = 1
dt = 0.1
t_total = 100
x0, y0 = 2,3

#======FONCTIONS=====
def lotka(t,x,y):
    """
    définition des équations de lotka-volterra pour rk4
    """
    dx = a*x - b*x*y
    dy = -g*y + d*x*y
    return dx, dy

def rk4():
    """
    méthode de runge-kutta à l'ordre 4 
    """
    data_x = []
    data_y = []
    t = 0
    t0 = 0
    x, y = x0, y0
    while t < t_total:
        x1, y1 = lotka(t,x,y)
        x2,y2 = lotka(t+(dt/2), x + (dt/2)*x1, y + (dt/2)*y1)
        x3,y3 = lotka(t+(dt/2), x + (dt/2)*x2, y + (dt/2)*y2)
        x4,y4 = lotka(t+(dt/2), x + dt*x3    , y + dt*y3    )
        x = x + (dt/6)*(x1+2*x2+2*x3+x4)
        y = y + (dt/6)*(y1+2*y2+2*y3+y4)
        t += dt
        data_x.append(x)
        data_y.append(y)
    return data_x, data_y

#=======PLOT=======
poisson, requin = rk4()
tab_t = [n*dt for n in range(1001)]
plt.plot(tab_t, poisson)
plt.plot(tab_t, requin)
plt.show()

