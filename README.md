# custom-malloc

![reviewed with AI assistance](https://img.shields.io/badge/reviewed%20with-AI%20assistance-yellowgreen)

Implementación personalizada de un allocator de memoria dinámica en C++ que simula el comportamiento de `malloc` y `free`.

## Características

- **Asignación de memoria dinámica**: Solicita memoria al sistema operativo mediante `sbrk`.
- **Alineación de 8 bytes**: Garantiza que los datos estén correctamente alineados.
- **Splitting**: Divide bloques grandes en bloques más pequeños para optimizar el uso de memoria.
- **Coalescing**: Fusiona bloques libres contiguos para evitar fragmentación.
- **Gestión de metadatos**: Cada bloque incluye información sobre su tamaño y estado.

## Compilación

Necesita Linux o WSL, con `g++` y `make`: usa `sbrk`, que no existe en Windows nativo.

```bash
make
```

Genera el ejecutable en `bin/demo`.

## Ejecución

```bash
./bin/demo
```

## Tests

```bash
make test
```

Devuelve un código distinto de 0 si algún test falla.

## Limpieza

```bash
make clean
```

## Licencia

MIT License © 2026 Yassin