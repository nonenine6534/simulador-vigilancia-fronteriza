# Simulador de vigilancia fronteriza

Simula patrullas de observación por sectores y un registro de incidencias
ordenado por prioridad, para practicar gestión y cobertura sin datos reales.

## Problema que resuelve

Contar patrullas no dice si la zona está cubierta: un sector con una sola
persona no debería contar como cubierto. El programa exige un mínimo de
2 personas por sector, calcula el porcentaje de cobertura, lista los sectores
sin cubrir y ordena las incidencias de mayor a menor prioridad.

## Cómo ejecutar

```bash
g++ -std=c++17 -o app main.cpp && ./app
./app --test
```

## Ejemplo

Con los datos de ejemplo (sectores Norte, Centro, Sur y Costa) la cobertura
es del 50 %: Sur tiene solo 1 persona y Costa no tiene patrulla. La incidencia
más urgente es el sensor sin señal en Norte (prioridad 3).

## Nota

Proyecto de práctica de Carlos Destrades (nonenine6534), serie de 70 repos.
Simulación educativa de observación y registro; sin datos reales sensibles.
