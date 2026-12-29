// Simulador de vigilancia fronteriza: patrullas de observación e incidencias.
// Cobertura de sectores e incidencias por prioridad. Modo --test incluido.
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cassert>
struct Patrulla{std::string nombre; std::string sector; int personas;};
struct Incidencia{std::string sector; std::string descripcion; int prioridad;}; //1 baja..3 alta
double cobertura(const std::vector<Patrulla>& p,const std::vector<std::string>& sectores){
    if(sectores.empty()) return 0;
    int cubiertos=0;
    for(auto &s:sectores){
        bool ok=false;
        for(auto &x:p) if(x.sector==s && x.personas>=2) ok=true;
        if(ok) cubiertos++;
    }
    return 100.0*cubiertos/sectores.size();
}
std::vector<Incidencia> ordenar(std::vector<Incidencia> v){
    std::stable_sort(v.begin(),v.end(),[](const Incidencia& a,const Incidencia& b){return a.prioridad>b.prioridad;});
    return v;
}
std::vector<std::string> sectoresSinCubrir(const std::vector<Patrulla>& p,const std::vector<std::string>& sectores){
    std::vector<std::string> r;
    for(auto &s:sectores){
        bool ok=false;
        for(auto &x:p) if(x.sector==s && x.personas>=2) ok=true;
        if(!ok) r.push_back(s);
    }
    return r;
}
int main(int argc,char** argv){
    std::vector<std::string> sectores={"Norte","Centro","Sur","Costa"};
    std::vector<Patrulla> patrullas={{"Patrulla 1","Norte",3},{"Patrulla 2","Centro",2},{"Patrulla 3","Sur",1}};
    std::vector<Incidencia> inc={{"Sur","Valla dañada",2},{"Norte","Sensor sin señal",3},{"Centro","Camino bloqueado",1}};
    if(argc>1 && std::string(argv[1])=="--test"){
        assert(cobertura(patrullas,sectores)==50.0);
        auto sin=sectoresSinCubrir(patrullas,sectores);
        assert(sin.size()==2 && sin[0]=="Sur" && sin[1]=="Costa");
        auto ord=ordenar(inc);
        assert(ord[0].prioridad==3 && ord[2].prioridad==1);
        assert(cobertura({},sectores)==0.0);
        std::cout<<"4 pruebas OK\n"; return 0;
    }
    std::cout<<"Cobertura (mínimo 2 personas por sector): "<<cobertura(patrullas,sectores)<<"%\n";
    std::cout<<"Sin cubrir:";
    for(auto &s:sectoresSinCubrir(patrullas,sectores)) std::cout<<" "<<s;
    std::cout<<"\nIncidencias por prioridad:\n";
    for(auto &i:ordenar(inc)) std::cout<<"- ["<<i.prioridad<<"] "<<i.sector<<": "<<i.descripcion<<"\n";
    return 0;
}
