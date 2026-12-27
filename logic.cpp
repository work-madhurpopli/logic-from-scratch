//logic in c++;
#include <bits/stdc++.h>
#include <termios.h>
#include <unistd.h>
using namespace std;

int bintodec(vector<int> bin){
    int dec = 0;
    for(size_t i =0;i<bin.size();++i){
        dec+=bin[i]<<i;
    }

    return dec;
}

struct NAND{
    int A,B;
    
    int op()
    {
        return !(A&&B);
    }
};

struct AND{
    int A,B;

    int op()
    {
        NAND n1, n2;

        n1.A = A;
        n1.B = B;

        n2.A = n1.op();
        n2.B = n1.op();

        return n2.op();
    }
};

struct OR{
    int A,B;

    int op(){
        NAND n1,n2,n3;

        n1.A = A;
        n1.B = A;
        n2.A = B;
        n2.B = B;
        n3.A = n1.op();
        n3.B = n2.op();

        return n3.op();
    }
};

struct NOT{
    int A;
    NAND n1;
    int op(){
        n1.A = A;
        n1.B = A;

        return n1.op();
    }
};

struct TOR{
    int A,B,C;
    OR o1, o2;
    int op(){
        o1.A = A;
        o1.B = B;
        o2.A = o1.op();
        o2.B = C;

        return o2.op();
    }
};

struct XOR{
    int A,B;

    int op()
    {
        NAND n1,n2,n3,n4;
        n1.A = A;
        n1.B = B;
        n2.A = A;
        n2.B = n1.op();
        n3.A = n1.op();
        n3.B = B;
        n4.A = n2.op();
        n4.B = n3.op();

        return n4.op();
    }
};

struct NOR{
    int A, B;
    OR org;
    NOT notg;

    int op(){
        org.A = A;
        org.B = B;
        notg.A = org.op();

        return notg.op();
    }
};

struct TAND{
    int A,B,C;
    AND andg1,andg2;

    int op(){
        andg1.A = A;
        andg1.B = B;
        andg2.A = andg1.op();
        andg2.B = C;

        return andg2.op();
    }
};

int ANDop(int a, int b){
    AND andg;
    andg.A = a;
    andg.B = b;

    return andg.op();
}

int ORop(int a, int b){
    OR org;
    org.A = a;
    org.B = b;

    return org.op();
}

int NOTop(int a){
    NOT notg;
    notg.A = a;

    return notg.op();
}

int XORop(int a, int b){
        XOR x;
        x.A = a;
        x.B = b;
        return x.op();
}

int TANDop(int a, int b, int c){
    TAND g;
    g.A = a;
    g.B = b;
    g.C = c;

    return g.op();
}

struct HAdder{
    int X,Y;
    XOR xor1;
    AND and1;
    int S(){
        xor1.A = X;
        xor1.B = Y;

        return xor1.op();
    }
    int C(){
        and1.A = X;
        and1.B = Y;

        return and1.op();
    }
    
};

struct FAdder{
    int X,Y,Cin;
    HAdder ha1, ha2;
    OR or1;
    int S(){
        ha1.X = X;
        ha1.Y = Y;
        ha2.X = ha1.S();
        ha2.Y = Cin;

        return ha2.S();
    }
    int Cout(){
        or1.A = ha2.C();
        or1.B = ha1.C();

        return or1.op();
    }
};

struct FourBitRCA{
    vector<int> A, B;
    int Cin;
    FAdder f1,f2,f3,f4;
    vector<int> S(){
        vector<int> s(4);
        f1.X = A[0];
        f1.Y = B[0];
        f1.Cin = Cin;
        s[0] = f1.S();

        f2.X = A[1];
        f2.Y = B[1];
        f2.Cin = f1.Cout();
        s[1] = f2.S();

        f3.X = A[2];
        f3.Y = B[2];
        f3.Cin = f2.Cout();
        s[2] = f3.S();

        f4.X = A[3];
        f4.Y = B[3];
        f4.Cin = f3.Cout();
        s[3] = f4.S();

        return s;
    }

    int C4(){
        S();
        return f4.Cout();
    }

};

struct FourBitAdderSubtractor{
    vector<int> A,B;
    int M,Cin;
    vector<XOR> x = vector<XOR>(4);
    FourBitRCA fbrca1;

    vector<int> S(){
        vector<int> b(4);
        for(size_t i=0;i<b.size();++i){
            x[i].A = B[i];
            x[i].B = M;
            b[i] = x[i].op();
        }

        fbrca1.A = A;
        fbrca1.B = b;
        fbrca1.Cin = Cin;
        
        return fbrca1.S();
    }

    int C4(){
        S();
        return fbrca1.C4();
    }

};

struct NbitCLA{
    int n,Cin;
    vector<int> A,B;
    vector<int> P,G,C;

    NbitCLA(int n){
        this->n = n;
        A.resize(n);
        B.resize(n);
        P.resize(n);
        G.resize(n);
        C.resize(n+1);
    }

    vector<int> S() {
        vector<int> s(n);
        C[0] = Cin;

        //propagate and generate:
        for(int i=0;i<n;++i){
            P[i] = XORop(A[i],B[i]);
            G[i] = ANDop(A[i],B[i]);
        }
        
        //carries:
        for(int k=1;k<=n;++k){
            int carry= 0;
            //Generate Terms :
            for(int t=0;t<k;++t){
                int term = G[t];
                for(int j=t+1;j<k;++j){
                    term = ANDop(term, P[j]);
                }
                carry = ORop(carry,term);
            }
            int term = Cin;
            for(int j=0;j<k;++j){
                term = ANDop(term, P[j]);
            }

            C[k] = ORop(carry, term);
        }

        for(int i=0;i<n;++i){
            s[i] = XORop(P[i], C[i]);
        }

        return s;
    }

    int Cout(){
        S();
        return C[n];
    }

    int Overflow(){
        S();
        int of = XORop(C[n-1], C[n]);
        return of;
    }

};

struct FourBitBCDAdder{
    NbitCLA nbcla1{4}, nbcla2{4};
    vector<int> A,B, temp;
    OR orgate1, orgate2;
    AND and1, and2;

    void setup(){
        nbcla1.A = A;
        nbcla1.B = B;
        nbcla1.Cin = 0;
        
        temp = nbcla1.S();
    }

    int Cout(){
        setup();

        and1.A = temp[3];
        and1.B = temp[2];
        and2.A = temp[3];
        and2.B = temp[1];
        
        orgate1.A = and1.op();
        orgate1.B = and2.op();
        orgate2.A = orgate1.op();
        orgate2.B = nbcla1.C[4];
        
        return orgate2.op();
    }

    vector<int> S(){
        int k = Cout();
        cout << "First CLA output : ";
        for(int i=3;i>=0;--i){
            cout << temp[i];
        }
        cout << "\nCorrection signal : " << k << endl;
        nbcla2.A = temp;
        nbcla2.B[0] = 0;
        nbcla2.B[1] = k;
        nbcla2.B[2] = k;
        nbcla2.B[3] = 0;
        nbcla2.Cin = 0;

        vector<int> result = nbcla2.S();
        cout << "Second CLA output : ";
        for(int i=3;i>=0;--i){
            cout << result[i];
        }

        cout << endl;

        return result;
    }
};   

struct NbitShiftAddMultiplier{
    int n;
    vector<int> A,B;

    NbitShiftAddMultiplier(int n){
        this-> n = n;
        A.resize(n);
        B.resize(n);
    }

    vector<int> Multiply(){
        vector<int> product(2*n, 0);
        for(int i=0;i<n;++i){
            vector<int> partial(2*n,0);
            for(int j=0;j<n;++j){
                partial[i+j] = ANDop(A[j], B[i]);
            }
            NbitCLA adder(2*n);
            adder.A = product;
            adder.B = partial;
            adder.Cin =0;

            product = adder.S();
        }

        return product;
    }
};

struct NBitBoothMultiplier{
    int n;
    vector<int> M,A,Q;
    int Q_1;

    NBitBoothMultiplier(int n){
        this-> n = n;
        M.resize(n);
        A.resize(n);
        Q.resize(n);
        Q_1 = 0;
    }

    //subtract = 0-> A+M;
    //subtract = 1-> A-M;
    vector<int> AddSub(int subtract){
        NbitCLA adder(n);
        adder.A = A;
        
        for(int i=0;i<n;++i){
            XOR x;
            x.A = M[i];
            x.B = subtract;

            adder.B[i] = x.op();
        }

        adder.Cin = subtract;

        return adder.S();
    }

    void shift(){
        vector<int> oldA = A;
        vector<int> oldQ = Q;

        int sign = oldA[n-1];

        //shifting A to the right, preserving sign bit.
        A[n-1] = sign;
        for(int i=n-2;i>=0;--i){
            A[i] = oldA[i+1];
        }
        Q[n-1] = oldA[0];
        for(int i=n-2;i>=0;--i){
            Q[i] = oldQ[i+1];
        }
        //Q_1 = old A's Q[0];
        Q_1 = oldQ[0];
    }

    vector<int> Multiply(){
        vector<int> multiplier = Q;
        A = vector<int>(n,0);
        Q = multiplier;
        Q_1 = 0;

        for(int i=0;i<n;++i){
            if(Q[0]==0 && Q_1 ==1){
                A = AddSub(0);
            }
            else if(Q[0]==1 && Q_1==0){
                A = AddSub(1);
            }

            shift();
        }

        vector<int> product(2*n);
        for(int i=0;i<n;++i){
            product[i] = Q[i];
            product[i+n] = A[i];
        }

        return product;
    }

};

//Decoders;

struct TwoxFourDecoder{
    int X,Y,En;
    vector<int> D;

    TwoxFourDecoder(){
        D.resize(4);
    }

    vector<int> Decode(){
        int notX = NOTop(X);
        int notY = NOTop(Y);

        D[0] = ANDop(En, ANDop(notX,notY));
        D[1] = ANDop(En, ANDop(notX, Y));
        D[2] = ANDop(En, ANDop(X, notY));
        D[3] = ANDop(En, ANDop(X,Y));
        
        return D;
    }

};

struct ThreeToEightDecoder{
    int X,Y,Z;
    vector<int> D;

    TwoxFourDecoder decod1, decod2;
    
    ThreeToEightDecoder(){
        D.resize(8);
    }

    vector<int> Decode(){
        decod1.X = Y;
        decod1.Y = Z;
        decod1.En = NOTop(X);

        decod2.X = Y;
        decod2.Y = Z;
        decod2.En = X;

        vector<int> lower = decod1.Decode();
        vector<int> upper = decod2.Decode();

        for(int i=0;i<4;++i){
            D[i] = lower[i];
            D[i+4] = upper[i];
        }

        return D;
    }
};

//had to make 5:32 decoder later because I needed it for RV32I ISA specifications;
struct Decoder5to32{
    vector<int> In;
    vector<int> Out;
    int En;

    Decoder5to32(){
        In.resize(5);
        Out.resize(32);
        En = 0; //1 to change;
    }

    vector<int> Decode(){
        for(int i=0;i<32;++i){
            Out[i] = 0;
        }
        if(En != 0){
            int pos = bintodec(In);
            Out[pos] = 1;
        }

        return Out;
    }
};

//MUXs; 

struct SimpleMUX{
    //this is a 2:1 MUX
    int I0, I1, S;

    int op(){
        int output1 = ORop(ANDop(I0,NOTop(S)),ANDop(I1, S));

        return output1;
    }
};

struct FourOneMUX{
    vector<int> I;
    vector<int> S;
    SimpleMUX mux1, mux2, mux3;

    FourOneMUX(){
        I.resize(4);
        S.resize(2);
    }

    int Mux_op(){
        mux1.I0 = I[0];
        mux1.I1 = I[1];
        mux1.S = S[0];
        mux2.I0 = I[2];
        mux2.I1 = I[3];
        mux2.S = S[0];

        mux3.I0 = mux1.op();
        mux3.I1 = mux2.op();
        mux3.S = S[1];

        return mux3.op();
    }

};

struct FullAdderUsingMUX{
    int A,B,Cin;
    FourOneMUX mux1, mux2;

    int sum(){
        //sum : 
        mux1.I = {Cin, NOTop(Cin), NOTop(Cin), Cin};
        mux1.S = {A, B};
        //carry : 
        mux2.I = {0,Cin,Cin,1};
        mux2.S = {A, B};

        int sum = mux1.Mux_op();
        return sum;
    }

    int cout(){
        sum();
        int cout = mux2.Mux_op();
        return cout;
    }

};

//Demultiplexers;

struct SimpleDEMUX{
    int I;
    vector<int> S;
    vector<int> D;
    TwoxFourDecoder decoder;
    
    SimpleDEMUX(){
        S.resize(2);
        D.resize(4);
    }

    vector<int> DEMUXop(){
            decoder.En = I;
            decoder.X = S[1];
            decoder.Y = S[0];
            D = decoder.Decode();

        return D;
    }
};

struct OneEightDEMUX{
    int I;
    vector<int> S;
    vector<int> D;
    SimpleDEMUX demux1, demux2;

    OneEightDEMUX(){
        S.resize(3);
        D.resize(8);
    }

    vector<int> DEMUXop(){
        demux1.I = ANDop(I, NOTop(S[2])); //Also a 1:2 DEMUX but i didn't make a 1:2 DEMUX, so it's fine, we'll just take ANDop(I, NOTop(S[2]));
        demux1.S[1] = S[1];
        demux1.S[0] = S[0];

        demux2.I = ANDop(I, S[2]);
        demux2.S[1] = S[1];
        demux2.S[0] = S[0];

        vector<int> temp1 = demux1.DEMUXop();
        vector<int> temp2 = demux2.DEMUXop();
        
        for(int i=0;i<4;++i){
            D[i] = temp1[i];
            D[i+4] = temp2[i];
        }

        return D;
    }
};

struct N1MUX{
    vector<int> In;
    vector<int> Select;
    int n;

    N1MUX(int N) : n(N){
        int bits = 0;
        while((1 << bits) < N) ++bits;
        In.resize(N);
        Select.resize(bits);
    }

    int op(){
        //converting select binary to decimal;
        int dec = 0;
        for(size_t i=0;i<Select.size();++i){dec+=(Select[i]<<i);}

        return In[dec];
    }
};

//We can also construct similar FullAdder using a DEMUX like we did with MUXs, but I won't do that because it's simple and almost the same thing, we just need to connect multiple OR gates for that to complete the SOP minterm expression

//That was all for combinational circuits;
//Now I'm going to be moving to sequential circuits;

struct SRLatchNOR{
    int S,R;
    int Q,Qbar;
    bool valid;

    SRLatchNOR(){
        //Reset when starts;
        S = 0;
        R = 0;
        Q = 0;
        Qbar = 1;
        valid = true;
    }

    void update(){
        //Update the state using NOR gates;
        if (S==0 && R==0){
            //No change condition
            valid = true;
        }
        else if (S==0 && R==1){
            //Reset;
            Q = 0;
            Qbar = 1;
            valid = true;
        }
        else if (S==1 && R==0){
            //Set;
            Q = 1;
            Qbar = 0;
            valid = true;
        }
        else if (S==1 && R==1){
            Q = 0;
            Qbar = 0;
            valid = false;
            cout << "Invalid !!" << endl;
        }
    }
};

struct SRlatchNAND{
    //Latch that uses Active low inputs instead of high ones;
    //Also S and R are essentially just Sbar and Rbar but Im using the usual S and R to keep simplicity;
    int S,R,En ;
    int Q, Qbar;
    bool valid;

    SRlatchNAND(){
        S = 1;
        R = 1;
        Q = 0;
        Qbar = 1;
        En =  0;
        valid = true;
    }

    void update(){
        if(S==1&&R==1){
            //No change; Memory
            valid = true;
        }
        else if (S==0 && R==1){
            //Set cond;
            Q = 1;
            Qbar = 0;
            valid = true;
        }
        else if (S==1 && R==0){
            //Reset cond;
            Q = 0;
            Qbar = 1;
            valid = true;
        }
        else if(S==0 && R==0){
            //Invalid cond;
            Q = 1;
            Qbar = 1;
            valid = false;
            cout << "Invalid OP" << endl;
        }
    }

};
//Now after this I'll be taking most of my sequential using NAND latches;

struct SRLatchNANDwEN{
    int S, R;
    int notS, notR;
    int En;

    SRlatchNAND latch;

    SRLatchNANDwEN(){
        S= 1;
        R= 1;
        En = 0;
    }

    void update(){
        notS = NOTop(S);
        notR = NOTop(R);
        
        latch.R = NOTop(ANDop(En, R));
        latch.S = NOTop(ANDop(En, S));

        latch.update();
    }
};

//Clock;

struct Clock{
    int CLK, CLKbar;
    int TriggerType;  // 1 = Positive, 0 = Negative

    Clock(char initialTrigger = 'P') {
        CLK = 0;
        CLKbar = 1;

        if(initialTrigger == 'P' || initialTrigger == 'p')
            TriggerType = 1;
        else
            TriggerType = 0;
    }

    void toggle() {
        CLK = NOTop(CLK);
        CLKbar = NOTop(CLKbar);
    }

    void display() {
        cout << "\nCLK        = " << CLK;
        cout << "\nCLKbar     = " << CLKbar;
        cout << "\nTriggering = "
             << (TriggerType ? "Positive" : "Negative") << endl;
    }
};

struct Dlatch{
    int D, En;
    int Q, Qbar;

    SRLatchNANDwEN latch;

    Dlatch(){
        D=0;
        En=1;
        Q=0;
        Qbar=1;
    }

    void update(){
        latch.S = D;
        latch.R = NOTop(D);
        latch.En = En;

        latch.update();

        Q = latch.latch.Q;
        Qbar = latch.latch.Qbar;
    }
};

char getKey(){
    termios oldt, newt;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;

    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    char ch;
    read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return ch;
};

char ManualClock(Clock &clk) {
    char key = getKey();

    if(key == ' ') {
        clk.toggle();
    }
    else if(key == 'P' || key == 'p') {
        clk.TriggerType = 1;
    }
    else if(key == 'N' || key == 'n') {
        clk.TriggerType = 0;
    }

    if(key == ' ' || key == 'P' || key == 'p' ||
       key == 'N' || key == 'n') {
        clk.display();
    }

    return key;
}

struct JKLatch{
    int J,K;
    int En;
    int Q,Qbar;

    SRlatchNAND srlatch;

    JKLatch(){
        J = 0;
        K = 1;
        Q = 0;
        Qbar = 1;
    }

    void update(){
        srlatch.S = NOTop(TANDop(J,En,Qbar));
        srlatch.R = NOTop(TANDop(K,En,Q));

        srlatch.update();

        Q = srlatch.Q;
        Qbar = srlatch.Qbar;
    }
};

//FlipFlops;

struct DFlipFlop{
    int D;
    int Pre, Clr;
    int Q, Qbar;
    Clock &clock;

    Dlatch master, slave;

    DFlipFlop(Clock &clock) : clock(clock){
        D = 0;
        Q = 0;
        Qbar = 1;
        Pre = 1;
        Clr = 1;
    }

    void update(){

        if(Pre == 0 && Clr == 0){
            cout << "Invalid Preset and Clear combination !! " << endl;
        }
        else if(Pre == 0){
            Q = 1;
            Qbar = 0;
            return;
        }
        else if(Clr == 0){
            Q = 0;
            Qbar = 1;
            return;
        }

        //Trigger mode ;
        if(clock.TriggerType == 1){
            master.En = clock.CLKbar;
            slave.En = clock.CLK;
        }
        else{
            master.En = clock.CLK;
            slave.En = clock.CLKbar;
        }

        //MASTER
        master.D = D;
        master.update();

        //SLAVE
        slave.D = master.Q;
        slave.update();

        //O/p:
        Q = slave.Q;
        Qbar = slave.Qbar;
    }
};

struct JKFlipFLop{
    int J, K;
    Clock &jkclock;
    int Q,Qbar;

    JKLatch master, slave;

    JKFlipFLop(Clock &jkclock) 
    : jkclock(jkclock){
        //Reset conditions;
        J = 0;
        K = 1;
        Q = 0;
        Qbar = 1;
    }

    void update(){
        //MASTER
        master.J = J;
        master.K = K;
        
        if(jkclock.TriggerType == 1){
            master.En = jkclock.CLKbar;
            slave.En = jkclock.CLK;
        }
        else if (jkclock.TriggerType == 0){
            master.En = jkclock.CLK;
            slave.En = jkclock.CLKbar;
        }
        else{
            cout << "Invalid trigger type !" << endl;
            return;
        }

        master.update();

        //SLAVE
        slave.J = master.Q;
        slave.K = master.Qbar;

        slave.update();

        Q = slave.Q;
        Qbar = slave.Qbar;
    }
};

struct TFlipFlop{
    int T;
    Clock &tclk;
    DFlipFlop dff;
    int Q, Qbar;

    TFlipFlop(Clock &clk) : tclk(clk), dff(clk){
        T = 0;
        Q = 0;
        Qbar = 1;
    }

    void update(){
        dff.D = XORop(T,Q);
        dff.update();

        Q = dff.Q;
        Qbar = dff.Qbar;
    }
};

//Registers;
//PIPO register;
struct nBitRegister{
    vector<int> I;
    vector<int> Q;
    int Ld;
    vector<SimpleMUX> mux;
    vector<DFlipFlop> flipflop;
    Clock &registerclk;
    int n;

    nBitRegister(int n, Clock &clk) : registerclk(clk), n(n){
        I.resize(n);
        Q.resize(n);
        mux.resize(n);
        Ld = 0;

        for(int i=0;i<n;++i){
            flipflop.emplace_back(registerclk);
            flipflop[i].Q = 0;
            flipflop[i].Qbar = 1;
            flipflop[i].Pre = 1;
            flipflop[i].Clr = 1;
        }
    }

    void registerop(){
        
        for(int i=0;i<n;++i){
            //MUX i/p and o/p;
            mux[i].I0 = Q[i];
            mux[i].I1 = I[i];
            mux[i].S = Ld;
            
            flipflop[i].D = mux[i].op();         
        }

        //update;
        for(int i=0;i<n;++i){
            flipflop[i].update();
        }

        //outputs;
        for(int i=0;i<n;++i){
            Q[i] = flipflop[i].Q;
        }
    }
};

enum class ALUop {ADD = 0b0000, SUB = 0b1000,
                  SLL = 0b0001, SLT = 0b0010, SLTU = 0b0011,
                  XOR = 0b0100, SRL = 0b0101, SRA = 0b1101,
                  OR  = 0b0110, AND = 0b0111};

struct ALUbit{
    int A,B,Cin;
    int M;
    int Sum, Cout, andOut, orOut, xorOut;

    FAdder fa;

    void op(){
        fa.X = A;
        int bin = XORop(B,M);
        fa.Y = bin;
        fa.Cin = Cin;
        Sum = fa.S();
        Cout = fa.Cout();
        andOut = ANDop(A,B);
        orOut = ORop(A,B);
        xorOut = XORop(A,B);
    }
};

struct FourBitALU{
    /*
    ALU Architecture decided : Each operation gets a 4-bit code. I've matched RISC-V's funct3 (low 3 bits) and bit 5 (the top bit here);
    10 operations : 
    0   ADD A+B
    1   SUB A-B
    2   SLL A shifted left by B1B0, filled with 0
    3   SLT 1 (A<B)(signed), else 0
    4   SLTU 1 (A<B) (unsigned), else 0
    5   XOR A^B
    6   SRL A shifted right by B1B0, filled with 0
    7   SRA A shifted right by B1B0, filled with sign bit
    8   OR A | B
    9   AND A & B
    */
    vector<int> A, B;
    vector<ALUbit> bits;
    ALUop opcode; //(basically the select lines for the resmux)
    vector<int> Res;
    int Zero, Negative, Carry, Overflow;
    vector<N1MUX> resmux;

    FourBitALU() : resmux(4, N1MUX(16)){
        A.resize(4);
        B.resize(4);
        Res.resize(4);
        bits.resize(4);
        opcode = ALUop::ADD;
        Zero = Negative = Carry = Overflow = 0;
    }

    //add,sub operations;
    void addSub(int M){
        bits[0].Cin = M;
        for(int i=0;i<4;++i){
            bits[i].A = A[i];
            bits[i].B = B[i];
            bits[i].M = M;
            if(i!=0) bits[i].Cin = bits[i-1].Cout;
            bits[i].op();
        }

        Carry = bits[3].Cout;
        Overflow = XORop(bits[3].Cin, bits[3].Cout);
    }
    
    //shifter unit;
    vector<int> shiftStage(const vector<int> &in, int dist, int sel, bool left, int fill){
        vector<int> out(4);

        for(int i=0;i<4;++i){
            if(sel == 0) out[i] = in[i];
            else{
                int src;
                if(left) src = i - dist;
                else src = i + dist;

                if(src >=0 && src<4) out[i] = in[src];
                else out[i] = fill;
            }
        }

        return out;
    }

    vector<int> shifter(){
        bool left = (opcode == ALUop::SLL);
        int fill = 0;
        
        if(opcode == ALUop::SRA){
            fill = A[3]; //A[3] is signed bit
        }
        
        vector<int> s1 = shiftStage(A, 1, B[0], left, fill);
        vector<int> s2 = shiftStage(s1, 2, B[1], left, fill);
        
        return s2;
    }

    vector<int> op(){
        //M = 1 : SUB, SLT, SLTU;
        //M = 0 : everthing else
        vector<int> res(4);
        int M = (opcode == ALUop::SUB || opcode == ALUop::SLT || opcode == ALUop::SLTU) ? 1:0;
        addSub(M);
        //should have built a comparator honestly;

        int SLTsigned = XORop(bits[3].Sum, Overflow);
        int SLTunsigned = NOTop(Carry);
        
        vector<int> shifted = shifter();
        for(int i=0;i<4;++i){
            resmux[i].In[static_cast<int>(ALUop::ADD)] = bits[i].Sum;
            resmux[i].In[static_cast<int>(ALUop::SUB)] = bits[i].Sum;
            resmux[i].In[static_cast<int>(ALUop::SLL)] = shifted[i];
            resmux[i].In[static_cast<int>(ALUop::SRL)] = shifted[i];
            resmux[i].In[static_cast<int>(ALUop::SRA)] = shifted[i];
            resmux[i].In[static_cast<int>(ALUop::SLT)] = (i==0) ? SLTsigned : 0;
            resmux[i].In[static_cast<int>(ALUop::SLTU)] = (i==0) ? SLTunsigned : 0;
            resmux[i].In[static_cast<int>(ALUop::XOR)] = bits[i].xorOut;
            resmux[i].In[static_cast<int>(ALUop::OR)] = bits[i].orOut;
            resmux[i].In[static_cast<int>(ALUop::AND)] = bits[i].andOut;
            

            for(int k=0;k<4;++k){
                resmux[i].Select[k] = (static_cast<int>(opcode) >> k) & 1;
            }

            res[i] = resmux[i].op();
        }

        //flags;
        Zero = NOTop(ORop(ORop(res[0], res[1]), ORop(res[2], res[3])));
        Negative = res[3];

        if(opcode != ALUop::ADD && opcode != ALUop::SUB){
            Carry = 0;
            Overflow = 0;
        }

        return res;
    }
};

//Register File;
//All according to RV32I

//32x 32-bit registers, accessed through a 5-bit address input for register location; holding a 32-bit value
struct nbitRegisterFile{
    Clock &clk;
    vector<int> write;
    vector<int> address;
    Decoder5to32 decoder;
    vector<nBitRegister> Bit32Register;
    vector<N1MUX> mux;
    int RegWrite;
    int n;

    nbitRegisterFile(int n, Clock &clk) : clk(clk), n(n){
        write.resize(n); //Input (to be written)
        address.resize(5); //(to be written to)
        mux.resize(n, N1MUX(32));
        RegWrite = 0; //1 to change;
        for(int i=0;i<32;++i){
            Bit32Register.emplace_back(n,clk);
        }
    }

    void writeData(){
        decoder.En = RegWrite; // Because RegWrite is a masterswitch;
        decoder.In = address;
        decoder.Decode();

        for(int i= 1;i<32;++i){ //Not 0 following x0 rule for no loading at 0th register;
            Bit32Register[i].I = write;
            Bit32Register[i].Ld = decoder.Out[i]; 
            Bit32Register[i].registerop();
        }
    }

    vector<int> read(vector<int> add){
        /*
        Construction : there will be N 32:1 MUXs, each of the N MUX will give output the ith(0->31) pins for each register so that the output is Nbit of each o/p of the MUXs;
        */
        vector<int> output(n);
        for(int i=0;i<n;++i){
            for(int j=0;j<32;++j){
                mux[i].In[j] = Bit32Register[j].Q[i];
            }
            mux[i].Select = add;
            output[i] = mux[i].op();
        }

        return output;
    }
};

    
int runALU(FourBitALU& alu, ALUop op, int a, int b){
    /*
    FourBitALU alu;
    auto s = [](int x){ return x >= 8 ? x - 16 : x; };   // 4-bit value read as signed
    for(int a=0; a<16; ++a){
        for(int b=0; b<16; ++b){
            if(runALU(alu, ALUop::ADD,  a, b) != ((a + b) & 15)) cout << "ADD  FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::SUB,  a, b) != ((a - b) & 15)) cout << "SUB  FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::AND,  a, b) != (a & b))        cout << "AND  FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::OR,   a, b) != (a | b))        cout << "OR   FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::XOR,  a, b) != (a ^ b))        cout << "XOR  FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::SLT,  a, b) != (s(a) < s(b)))  cout << "SLT  FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::SLTU, a, b) != (a < b))        cout << "SLTU FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::SLL,  a, b) != ((a << (b & 3)) & 15))    cout << "SLL  FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::SRL,  a, b) != (a >> (b & 3)))           cout << "SRL  FAIL " << a << " " << b << "\n";
            if(runALU(alu, ALUop::SRA,  a, b) != ((s(a) >> (b & 3)) & 15)) cout << "SRA  FAIL " << a << " " << b << "\n";
        }
    }
    cout << "ALU test finished\n";
    */
    for(int i=0;i<4;++i){
        alu.A[i] = (a>>i) & 1;
        alu.B[i] = (b>>i) & 1;
    }
    alu.opcode = op;
    vector<int> r = alu.op();
    int value = 0;
    for(int i=0; i<4;++i){
        value+=r[i] << i;
    }

    return value;
}

int main() {
    // Register file test: 32 registers x 32 bits (RV32I)
    Clock clk('P');
    nbitRegisterFile rf(32, clk);

    auto toBits = [](unsigned value, int width){
        vector<int> bits(width);
        for(int i=0; i<width; ++i) bits[i] = (value >> i) & 1;
        return bits;
    };
    auto toValue = [](const vector<int>& bits){
        unsigned value = 0;
        for(size_t i=0; i<bits.size(); ++i) value |= static_cast<unsigned>(bits[i]) << i;
        return value;
    };
    // One write = two calls: clock low (master loads), then clock high (slave loads).
    auto writeReg = [&](int reg, unsigned value, int enable){
        rf.address = toBits(reg, 5);
        rf.write = toBits(value, 32);
        rf.RegWrite = enable;
        rf.writeData();
        clk.toggle();
        rf.writeData();
        clk.toggle();
    };
    auto readReg = [&](int reg){ return toValue(rf.read(toBits(reg, 5))); };
    auto pattern = [](int reg){ return reg * 0x9E3779B9u + 3u; };  // a different value per register

    int fails = 0;
    auto check = [&](const char* name, int reg, unsigned expected){
        unsigned got = readReg(reg);
        if(got != expected){
            cout << name << " FAIL x" << reg << " expected " << expected << " got " << got << "\n";
            ++fails;
        }
    };

    // 1. Write every register, then read every register back (x0 must stay 0).
    for(int r=0; r<32; ++r) writeReg(r, pattern(r), 1);
    for(int r=0; r<32; ++r) check("write/read", r, r == 0 ? 0u : pattern(r));

    // 2. With RegWrite = 0 nothing may change.
    writeReg(5, 0xFFFFFFFFu, 0);
    check("RegWrite=0", 5, pattern(5));

    // 3. Overwriting one register must not disturb its neighbours.
    writeReg(7, 0xFFFFFFFFu, 1);
    check("overwrite", 7, 0xFFFFFFFFu);
    check("neighbour", 6, pattern(6));
    check("neighbour", 8, pattern(8));

    cout << "Register file test finished, failures: " << fails << "\n";
    return 0;
}