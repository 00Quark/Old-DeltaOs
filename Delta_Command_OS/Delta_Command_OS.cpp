// =========================================================
// PROJETO: DELTA_NET COMMAND OS (V15.0 - DEFINITIVE EDITION)
// AUTOR: DELTA ARCHITECT
// VISUAL: Triângulo Clássico + Logo Delta Corp.
// SISTEMA: Fullscreen, Explorer, IDs Manuais, Hierarquia.
// =========================================================

#define _WIN32_WINNT 0x0500 
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <windows.h> 
#include <filesystem> 
#include <iomanip>    
#include <sstream> 
#include <algorithm> 

using namespace std;
namespace fs = std::filesystem;

// --- CONFIGURAÇÕES ---
const string DIR_DB = "Database";
const string DIR_DFF_IDS = "Database/DFF_Ids";
const string DIR_DFF_SQUADS = "Database/DFF_Squads";
const string DIR_DSS = "Database/DSS_Contracts";

// --- ARTES ASCII (VISUAIS RESTAURADOS) ---

// 1. O Triângulo de Inicialização
const string ASCII_TRIANGLE = R"(
               @@               
              @@@@              
             @@@@@@             
            @@@@ @@@            
           @@@@   @@@           
          @@@@     @@@          
         @@@@       @@@         
       @@@@          @@@@       
      @@@@            @@@@      
     @@@@              @@@@     
    @@@@                @@@@    
   @@@@                  @@@@   
  @@@@                    @@@@  
 @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ 
 @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ 
)";

// 2. O Logo do Menu Principal (DELTA CORP)
const string LOGO_MAIN = R"(
 ______   _______  _       _________ _______  _______  _______  _______  _______ 
(  __  \ (  ____ \( \      \__   __/(  ___  )(  ____ \(  ___  )(  ____ )(  ____ )
| (  \  )| (    \/| (         ) (   | (   ) || (    \/| (   ) || (    )|| (    )|
| |   ) || (__    | |         | |   | (___) || |      | |   | || (____)|| (____)|
| |   | ||  __)   | |         | |   |  ___  || |      | |   | ||     __)|  _____)
| |   ) || (      | |         | |   | (   ) || (____/\| (___) || (\ (   | (      
(______/ (_______/(_______/   )_(   |/     \|(_______/(_______)|/  \__|/       
      [ CENTRAL COMMAND OPERATING SYSTEM ]
)";

const string HEADER_TXT_CLEAN = R"(
  ____  _____ _    _____  _      _____ ___  ____  ____  
 |  _ \| ____| |  |_   _|/ \    / ___// _ \|  _ \|  _ \ 
 | | | |  _| | |    | | / _ \  | |   | | | | |_) | |_) |
 | |_| | |___| |___ | |/ ___ \ | |___| |_| |  _ <|  __/ 
 |____/|_____|_____||_/_/   \_\ \____\\___/|_| \_\_|    
)";

struct Agente {
    string id;
    string cargo;
    string status;
};

// --- PROTOTIPAGEM ---
void forcarTelaCheiaReal();
void setupDiretorios();
void limparTela();
void introDeltaBoot(); // Restaurada
void loadingBarraBatch(string texto);
string gerarHashDSS();
string gerarID_DFF_Permanente();
void menuPrincipal();

// Módulos
void moduloDSS();
void moduloDFF_Recrutamento();
void moduloDFF_MontarEsquadrao();
void moduloGerenciarStatus();
void salvarRecrutaDFF(string id);
void salvarEsquadraoDFF(string nomeSq, vector<Agente> equipe);
void recalcularHierarquiaDFF(vector<Agente>& equipe);
vector<string> listarArquivos(string diretorio);

int main() {
    SetConsoleOutputCP(65001);
    srand((unsigned)time(0));

    // Força tela cheia
    forcarTelaCheiaReal();

    // Cria pastas
    setupDiretorios();

    // Roda a intro do Triângulo
    introDeltaBoot();

    // Entra no menu DELTA CORP
    menuPrincipal();

    return 0;
}

// =========================================================
// INTRO CLÁSSICA (TRIÂNGULO)
// =========================================================
void introDeltaBoot() {
    limparTela();
    // 1. Mostra o Triângulo
    cout << "\n" << ASCII_TRIANGLE << "\n\n";
    cout << "   INICIALIZANDO SISTEMA DELTA...\n";

    // 2. Barra de Loading embaixo
    int totalSteps = 32; // Largura da base do triângulo
    cout << "   [";
    for (int i = 0; i < totalSteps; i++) {
        cout << "█";
        Sleep(80); // Velocidade do loading
    }
    cout << "]\n";

    Sleep(800);
}

// =========================================================
// MENU PRINCIPAL (LOGO DELTA CORP)
// =========================================================
void menuPrincipal() {
    while (true) {
        limparTela();
        cout << LOGO_MAIN << "\n"; // Aqui aparece o DELTA CORP grandão
        cout << "===========================================================\n";
        cout << " [1] DSS - SECURITY CONTRACTS (Descartaveis)\n";
        cout << " [2] DFF - RECRUITMENT CENTER (Gerar/Add IDs)\n";
        cout << " [3] DFF - SQUAD DEPLOYMENT (Montar Pelotao)\n";
        cout << " [4] DATABASE EXPLORER (Gerenciar Status/KIA)\n";
        cout << " [5] SAIR DO SISTEMA\n";
        cout << "===========================================================\n";
        cout << ">> COMANDO: ";

        int op;
        if (!(cin >> op)) { cin.clear(); cin.ignore(10000, '\n'); op = 0; }

        switch (op) {
        case 1: moduloDSS(); break;
        case 2: moduloDFF_Recrutamento(); break;
        case 3: moduloDFF_MontarEsquadrao(); break;
        case 4: moduloGerenciarStatus(); break;
        case 5: exit(0);
        }
    }
}

// =========================================================
// RESTO DO SISTEMA (LÓGICA INALTERADA)
// =========================================================

void forcarTelaCheiaReal() {
    ShowWindow(GetConsoleWindow(), SW_SHOWMAXIMIZED);
    SendMessage(GetConsoleWindow(), WM_SYSCOMMAND, SC_MAXIMIZE, 0);
    INPUT ip; ip.type = INPUT_KEYBOARD; ip.ki.wScan = 0; ip.ki.time = 0; ip.ki.dwExtraInfo = 0;
    ip.ki.wVk = VK_F11; ip.ki.dwFlags = 0; SendInput(1, &ip, sizeof(INPUT));
    ip.ki.dwFlags = KEYEVENTF_KEYUP; SendInput(1, &ip, sizeof(INPUT));
    Sleep(100);
}

void moduloGerenciarStatus() {
    while (true) {
        limparTela();
        cout << "=== DATABASE EXPLORER ===\n";
        cout << " [1] DSS - CONTRATOS ATIVOS\n [2] DFF - ESQUADROES TATICOS\n [3] DFF - RECRUTAS (IDs)\n [0] VOLTAR\n>> ";
        int setor; cin >> setor; if (setor == 0) return;

        string diretorioAlvo; bool modoIndividual = false;
        if (setor == 1) diretorioAlvo = DIR_DSS;
        else if (setor == 2) diretorioAlvo = DIR_DFF_SQUADS;
        else if (setor == 3) { diretorioAlvo = DIR_DFF_IDS; modoIndividual = true; }
        else continue;

        vector<string> arquivos = listarArquivos(diretorioAlvo);
        if (arquivos.empty()) { cout << "\n[!] NENHUM ARQUIVO.\n"; Sleep(1500); continue; }

        limparTela(); cout << "ARQUIVOS EM " << diretorioAlvo << ":\n================================\n";
        for (size_t i = 0; i < arquivos.size(); i++) cout << " [" << (i + 1) << "] " << arquivos[i] << "\n";
        cout << "Escolha (0 sair): "; int escArq; cin >> escArq;
        if (escArq <= 0 || escArq > arquivos.size()) continue;

        string caminho = diretorioAlvo + "/" + arquivos[escArq - 1];

        if (!modoIndividual) {
            ifstream leitura(caminho); vector<string> linhas; string l; vector<int> editaveis;
            cout << "\n--- AGENTES ---\n";
            while (getline(leitura, l)) {
                linhas.push_back(l);
                if (l.find("[ ]") != string::npos) {
                    cout << " ID [" << editaveis.size() + 1 << "] " << l << "\n";
                    editaveis.push_back(linhas.size() - 1);
                }
            }
            leitura.close();
            cout << "\nLinha para editar (0 sair): "; int escAg; cin >> escAg;
            if (escAg > 0 && escAg <= editaveis.size()) {
                cout << "STATUS: [1]ACT [2]WIA [3]KIA [4]MIA: "; int st; cin >> st;
                string nSt = (st == 2) ? "🟡 WIA" : (st == 3) ? "🔴 KIA" : (st == 4) ? "⚫ MIA" : "🟢 ACT";
                string& alvo = linhas[editaveis[escAg - 1]];
                size_t pos = alvo.find_last_of("|");
                if (pos != string::npos) alvo = alvo.substr(0, pos + 2) + nSt;
                ofstream grav(caminho); for (const auto& x : linhas) grav << x << "\n"; grav.close();
                cout << "[OK] Atualizado.\n"; Sleep(1000);
            }
        }
        else {
            ifstream leitura(caminho); vector<string> linhas; string l;
            while (getline(leitura, l)) { linhas.push_back(l); cout << l << "\n"; } leitura.close();
            cout << "\n[1] MUDAR STATUS | [0] VOLTAR: "; int acao; cin >> acao;
            if (acao == 1) {
                cout << "[1]RESERVA [2]WIA [3]KIA [4]MIA: "; int st; cin >> st;
                string nSt = (st == 2) ? "STATUS: 🟡 WIA" : (st == 3) ? "STATUS: 🔴 KIA" : (st == 4) ? "STATUS: ⚫ MIA" : "STATUS: 🟢 RESERVA";
                for (auto& ln : linhas) if (ln.rfind("STATUS:", 0) == 0) ln = nSt;
                ofstream grav(caminho); for (const auto& x : linhas) grav << x << "\n"; grav.close();
                cout << "[OK] Atualizado.\n"; Sleep(1000);
            }
        }
    }
}

void moduloDFF_Recrutamento() {
    while (true) {
        limparTela(); cout << "=== DFF RECRUITMENT ===\n [1] AUTO EM MASSA\n [2] MANUAL\n [0] VOLTAR\n>> ";
        int op; cin >> op; if (op == 0) break;
        if (op == 1) {
            cout << "Qtd: "; int qtd; cin >> qtd; loadingBarraBatch("PROCESSANDO...");
            for (int i = 0; i < qtd; i++) { string id = gerarID_DFF_Permanente(); salvarRecrutaDFF(id); cout << " > " << id << "\n"; }
            Sleep(1500);
        }
        else if (op == 2) {
            char l; string n; cout << "Letra (A-Z): "; cin >> l;
            while (true) { cout << "5 Numeros: "; cin >> n; if (n.length() == 5 && all_of(n.begin(), n.end(), ::isdigit)) break; }
            stringstream ss; ss << (char)toupper(l) << n.substr(0, 2) << "-" << n.substr(2, 3);
            string id = ss.str(); loadingBarraBatch("REGISTRANDO " + id + "...");
            salvarRecrutaDFF(id); cout << "\n[OK] Registrado.\n"; Sleep(1500);
        }
    }
}

void moduloDFF_MontarEsquadrao() {
    limparTela(); cout << "=== DFF SQUAD ===\n";
    vector<string> disp = listarArquivos(DIR_DFF_IDS);
    if (disp.empty()) { cout << "\n[ERRO] Sem recrutas.\n"; Sleep(2000); return; }
    string nm; cout << "Operacao: "; cin.ignore(); getline(cin, nm);
    vector<Agente> eq;
    while (true) {
        limparTela(); cout << "OP: " << nm << " | EFETIVO: " << eq.size() << "\n-----------------\n";
        for (size_t i = 0; i < disp.size() && i < 20; i++) cout << " [" << i + 1 << "] " << disp[i].substr(0, disp[i].length() - 4) << "\n";
        cout << "-----------------\nEscolha (0 FIM): "; int esc; cin >> esc;
        if (esc == 0) break;
        if (esc > 0 && esc <= disp.size()) {
            Agente a; a.id = disp[esc - 1].substr(0, disp[esc - 1].length() - 4); a.status = "🟢 ACT"; a.cargo = "TBD";
            eq.push_back(a); disp.erase(disp.begin() + (esc - 1));
        }
    }
    if (!eq.empty()) { recalcularHierarquiaDFF(eq); loadingBarraBatch("CRIANDO SQUAD..."); salvarEsquadraoDFF(nm, eq); }
}

void recalcularHierarquiaDFF(vector<Agente>& eq) {
    int t = eq.size();
    for (int i = 0; i < t; i++) {
        if (i == 0) eq[i].cargo = (t >= 10) ? "CAPITAO  [Cmdo]" : (t >= 4) ? "TENENTE  [Lider]" : "SARGENTO [Lider]";
        else if (i == 1) eq[i].cargo = (t >= 10) ? "TENENTE  [Sub]" : (t >= 4) ? "SARGENTO [Sub]" : "CABO     [Apoio]";
        else eq[i].cargo = (i % 4 == 0) ? "CABO     [Squad]" : "SOLDADO  [Op.]";
    }
}

void moduloDSS() {
    limparTela(); cout << "=== DSS ===\nCliente: "; string c; cin.ignore(); getline(cin, c);
    cout << "Qtd: "; int q; cin >> q; loadingBarraBatch("GERANDO...");
    string id = "CTR-" + to_string(rand() % 9000 + 1000); ofstream f(DIR_DSS + "/DSS_" + id + ".txt");
    f << HEADER_TXT_CLEAN << "\nID: " << id << "\nCLIENTE: " << c << "\n\n";
    for (int i = 0; i < q; i++) {
        string cg = (i == 0) ? "SUPERVISOR" : (i == 1 && q > 5) ? "INSPETOR" : (i < q / 3) ? "OFICIAL SR" : "OFICIAL";
        f << "[ ] " << gerarHashDSS() << " | " << cg << " | 🟢 ACT\n";
    }
    f.close(); cout << "\n[OK] Salvo.\n"; Sleep(1500);
}

void setupDiretorios() {
    if (!fs::exists(DIR_DB)) fs::create_directory(DIR_DB);
    if (!fs::exists(DIR_DFF_IDS)) fs::create_directory(DIR_DFF_IDS);
    if (!fs::exists(DIR_DFF_SQUADS)) fs::create_directory(DIR_DFF_SQUADS);
    if (!fs::exists(DIR_DSS)) fs::create_directory(DIR_DSS);
}
vector<string> listarArquivos(string d) {
    vector<string> v; for (auto& e : fs::directory_iterator(d)) if (e.path().extension() == ".txt") v.push_back(e.path().filename().string()); return v;
}
string gerarHashDSS() { const string c = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"; string s; for (int i = 0;i < 5;i++) s += c[rand() % c.size()]; return s; }
string gerarID_DFF_Permanente() { char l = "ABCD"[rand() % 4]; stringstream ss; ss << l << setw(2) << setfill('0') << rand() % 100 << "-" << setw(3) << rand() % 1000; return ss.str(); }
void salvarRecrutaDFF(string id) { ofstream f(DIR_DFF_IDS + "/" + id + ".txt"); f << "ID: " << id << "\nSTATUS: 🟢 RESERVA\nDATA: " << __DATE__; f.close(); }
void salvarEsquadraoDFF(string n, vector<Agente> e) {
    ofstream f(DIR_DFF_SQUADS + "/DFF_SQD_" + to_string(rand() % 9000) + ".txt");
    f << HEADER_TXT_CLEAN << "\nOP: " << n << "\n--------------------------------\n";
    for (auto& a : e) f << "[ ] " << a.id << " | " << a.cargo << " | " << a.status << "\n";
    f.close(); cout << "\n[OK] Salvo.\n"; Sleep(1500);
}
void loadingBarraBatch(string t) { cout << "\n" << t << " ["; for (int i = 0;i < 20;i++) { cout << "█";Sleep(50); } cout << "] OK.\n"; }
void limparTela() { system("cls"); }