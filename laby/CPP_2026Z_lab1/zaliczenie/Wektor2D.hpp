class Wektor2D {
    private:
        double x, y;

    public:

        Wektor2D(double wspX, double wspY) { // mozna tez zrobic od razu wartosci
            x = wspX; 
            y = wspY;
            std::cout << "Utworzono wektor: x = " << x << ", y = " << y << "\n";
        }


        Wektor2D() { x = 0.; y = 0.; } // mozna zrobic pusty wektor
        
        ~Wektor2D() { 
            std::cout << "Nastapilo morderstwo wektora: \
            x = " << x << ", y = " << y << "\n"; 
        }

        static Wektor2D kart(double wspX, double wspY) {
            return Wektor2D{wspX, wspY};
        }

        static Wektor2D bieg(double r, double fi) {
            double wspX = r * cos(fi);
            double wspY = r * sin(fi);
            return Wektor2D{wspX, wspY};
        }

        double norm() { return sqrt(pow(x, 2) + pow(y, 2)); }
        void print() { std::cout << "x = " << x << ", y = " << y << "\n";}

        void setX(double wspX) { x = wspX; }
        void setY(double wspY) { y = wspY; }
        double getX() const { return x; }
        double getY() const { return y; }
};

Wektor2D operator+(const Wektor2D& v1, const Wektor2D& v2) {
    return Wektor2D::kart(v1.getX() + v2.getX(), v1.getY() + v2.getY());
};
double operator*(const Wektor2D& v1, const Wektor2D& v2) {
    return v1.getX()*v2.getX() + v1.getY()*v2.getY();
};