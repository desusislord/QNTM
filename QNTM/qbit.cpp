/*
This is a simple demo meant to provide
some intuition into the working process
behind quantum computers.
This simulation initializes a qubit
and applies quantum gates onto them
using matrix multiplication.
*/

#include <iostream>
#include <complex>
#include <vector>
#include <cmath>
#include <iomanip>

using Complex = std::complex<double>;


/*
Representing qubits as
a set of amplitudes α,β,
where α,β ∈ C (where alpha and beta belong to the set of complex numbers).
Represented as: |ψ⟩ = α|0⟩ + β|1⟩
Appha stores the amplitude for while Beta stores the amplitude for 
*/

struct Qubit{
    Complex alpha;
    Complex beta;

    Qubit() : alpha(1.0, 0.0), beta(0.0, 0.0) {} // Initializes the ground state |0⟩ to a probability of 1
    Qubit(Complex a, Complex b) : alpha(a), beta(b) {}

    /*
    The normalization function that
    ensures |α|² + |β|² = 1.
    This works by dividing both
    α & β by the square root of
    their size.
    α = α * 1/√s 
    β = β * 1/√s
    */

    void Normalize(){
        double s = std::norm(alpha) + std::norm(beta);
        if (s==0) return;
        double inv= 1.0/std::sqrt(s);
        
        alpha *= inv;
        beta *= inv;
    }

    void print(const std::string& label) const{
        std::cout << "\n--- " << label << " ---\n";
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "alpha_zero: " << alpha << " (|alpha|^2 Probability: " << std::norm(alpha) << ")\n";
        std::cout << "beta_one: " << beta << " (|beta|^2 Probability: " << std::norm(beta) << ")\n";
    }
};



/*
Gates
Represents a quantum gate as
a 2x2 Unitary Matrix.
Applying a gate means multiplying
this matrix by the qubit's state 
vector |ψ⟩ = (α, β)ᵀ to get a new 
state |ψ'⟩.
*/

struct Gate{
    Complex m[2][2];

    Qubit apply(const Qubit& p) const{
        Qubit r;
        r.alpha = m[0][0] * p.alpha + m[0][1] * p.beta;
        r.beta =  m[1][0] * p.alpha + m[1][1] * p.beta;
        
        return r;
    }
};


 
/*
Identity Gate (I)
The Identity Gate (I) is the quantum
equivalent of multiplying by 1.
It leaves the state completely
unchanged: I|ψ⟩ = |ψ⟩.

Matrix:
| 1  0 |
| 0  1 |

*/

Gate Identity_gate(){
    Gate G;
    G.m[0][0] = {1,0}; G.m[0][1] = {0,0};
    G.m[1][0] = {0,0}; G.m[1][1] = {1,0};

    return G;
}

/*
The NOT Gate, also known as 
the Pauli-X gate, flips the 
state:
It swaps the amplitudes of 
|0⟩ and |1⟩: X|0⟩ = |1⟩ and X|1⟩ = |0⟩.

Matrix:
| 0  1 |
| 1  0 |
*/

Gate NOT_gate(){
    Gate G;
    G.m[0][0] = {0,0}; G.m[0][1] = {1,0};
    G.m[1][0] = {1,0}; G.m[1][1] = {0,0};

    return G;
}

/*
Phase Flip Gate (Z)
The Pauli-Z gate performs a
phase flip on the |1⟩ state: Z|1⟩ = -|1⟩.
It is essential for the Oracle,
as it marks the target state 
without affecting its probability.

Matrix:
| 1  0 |
| 0 -1 |
*/

Gate Z_gate(){
    Gate G;
    G.m[0][0] = {1,0}; G.m[0][1] = {0,0};
    G.m[1][0] = {0,0}; G.m[1][1] = {-1,0};

    return G;
}

/*
The Hadamard Gate is used to
create superposition.
It maps the standard basis 
states to equal superposition 
states:
H|0⟩ = (|0⟩ + |1⟩)/√2
H|1⟩ = (|0⟩ - |1⟩)/√2

Matrix:
1/√2 * | 1  1 |
       | 1 -1 |
*/

Gate Hadamard_gate(){
    double s = 1.0/std::sqrt(2);
    Gate G;
    G.m[0][0] = {s,0}; G.m[0][1] = {s,0};
    G.m[1][0] = {s,0}; G.m[1][1] = {-s,0};

    return G;
}

Gate Oracle_gate() {
    Gate O;
    O.m[0][0] = {1, 0}; O.m[0][1] = {0,0};
    O.m[1][0] = {0, 0}; O.m[1][1] = {-1,0};

    return O;
}


int main(){
    std::cout<<"This is a ridiculously simple implementation\n";
    std::cout<<"of a qauntum computer using Shore's Algorithm"<<std::endl;

    Qubit Qu;
    Qu.print("Step 0: Initialize State 0");

    Gate Hadamard = Hadamard_gate();
    Gate Flip = Z_gate();
    Gate Oracle = Oracle_gate();
    Gate NOT = NOT_gate();

    // SHORE'S ALGORITHM
    Qu = Hadamard.apply(Qu);
    Qu.print("Step 1: Apply Hadamard Gate. Initialize Superposition");

    /*
    ORACLE APPLICATION
    */
    Qu = Oracle.apply(Qu);
    Qu.print("Step 2: Apply the Oracle. Flip the phase of |1");

    /*
    NOT APPLICATION
    */

    Qu = Hadamard.apply(Qu);
    Qu.print("Step 3: Apply Final Hadamard Gate (Full Diffuser for 1 Qubit, N=2 simulation).");


    Qu.Normalize();

    // --- RESULT ---
    std::cout << "\n------------------------------------------------------\n";
    std::cout << "SEARCH COMPLETE: Final Measurement Probabilities\n";
    std::cout << "------------------------------------------------------\n";
    
    double prob_0 = std::norm(Qu.alpha) * 100.0;
    double prob_1 = std::norm(Qu.beta) * 100.0;
    
    std::cout << "Probability of measuring wrong |0: " << prob_0 << "%\n";
    std::cout << "Probability of measuring target |1: " << prob_1 << "%\n";
    std::cout << "------------------------------------------------------\n";

    return 0;
}