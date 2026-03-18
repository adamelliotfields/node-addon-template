# node-addon-template

Template for building Node.js native addons with C++ using cmake-js and Node-API.

## Features

- C++ addon built with [cmake-js](https://github.com/cmake-js/cmake-js) and [node-addon-api](https://github.com/nodejs/node-addon-api) (Node-API)
- TypeScript with [tsgo](https://github.com/microsoft/typescript-go) type checking
- Linting with [biome](https://github.com/biomejs/biome)
- Testing with `node:test`
- No `node-gyp`

## Prerequisites

- A C++ compiler (gcc, clang, or MSVC)
- CMake 3.15+
- Ninja

## Usage

1. Rename `linalg` to your project name in `package.json`, `package-lock.json` and `CMakeLists.txt`.
2. Replace the example addon in `src/addon.cpp` with your own C++ code.
3. Update the TypeScript bindings in `src/addon.ts` to match.
4. Update tests in `test/addon.test.ts`.

## Scripts

```sh
pnpm build     # Compile the C++ addon
pnpm check     # Type check with tsgo
pnpm lint      # Lint with biome
pnpm lint:fix  # Auto-fix lint errors
pnpm test      # Run tests with node:test
pnpm start     # Run the example (Iris classifier)
pnpm clean     # Remove build artifacts
```

## Example

The template ships with a linear algebra addon (`transpose`, `matmul`, `solve`) and an Iris dataset classifier using OLS regression solved with Gaussian elimination.

```sh
$ pnpm start
Iris OLS Classifier
  Accuracy: 127/150 (84.7%)
Coefficients:
  setosa:
    intercept         +0.1182
    sepal length (cm) +0.0660
    ...
```

## Minimum Supported Node Version

Requires [22.18.0](https://github.com/nodejs/node/releases/tag/v22.18.0) or higher for TypeScript.
