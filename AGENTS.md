# node-addon-template

Template for building Node.js native addons with C++ using cmake-js and Node-API.

## Tree

```
.
├── AGENTS.md
├── CMakeLists.txt
├── README.md
├── biome.json
├── notes
│   └── *.md
├── package.json
├── src
│   ├── *.cpp
│   └── *.ts
├── test
│   └── *.test.ts
└── tsconfig.json
```

## Development

Use `pnpm` locally and `npm` in CI.

Run `npm i --package-lock-only` to sync the lock file after updating packages with `pnpm update`.

## Formatting

Use StandardJS style:

```yaml
printWidth: 100
tabWidth: 2
useTabs: false
semi: false
singleQuote: true
quoteProps: as-needed
trailingComma: none
bracketSpacing: true
objectWrap: preserve
arrowParens: always
```

## Type Checking

Use `pnpm check` to check for TypeScript errors. Use `tsgo` not `tsc` otherwise.

## Linting

Use `pnpm lint:fix` to automatically fix errors with Biome.

## Testing

Use `pnpm test` to run tests with `node --test`. We use `node:test` and `node:assert/strict`.

## Building

Use `pnpm build` to compile the C++ addon with cmake-js and Ninja. The output is `build/Release/<name>.node`.

## C++ Addon

C++ source lives in `src/addon.cpp`. Add new source files to the `file(GLOB ...)` in `CMakeLists.txt`.

TypeScript bindings live in `src/addon.ts`. Keep the `Addon` interface in sync with the C++ exports.

Consumers import from `src/addon.ts`, exported via `createRequire`, never directly from the `.node` file.

Use `node-addon-api` (C++ wrapper around Node-API) not raw `napi.h`.

## External References

- [Node-API](https://github.com/nodejs/node/blob/main/doc/api/n-api.md)
- [node-addon-api](https://github.com/nodejs/node-addon-api/blob/main/doc/README.md)
- [cmake-js](https://github.com/cmake-js/cmake-js/blob/master/README.md)
