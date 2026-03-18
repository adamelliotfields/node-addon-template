import { createRequire } from 'node:module'
import { join } from 'node:path'

export interface Matrix {
  rows: number
  cols: number
  data: Float64Array
}

interface Addon {
  transpose(a: Matrix): Matrix
  matmul(a: Matrix, b: Matrix): Matrix
  solve(a: Matrix, b: Matrix): Matrix
}

const require = createRequire(import.meta.url)
const addon: Addon = require(join('..', 'build', 'Release', 'linalg.node'))

export const transpose = addon.transpose
export const matmul = addon.matmul
export const solve = addon.solve

export function matrix(rows: number, cols: number, data: number[]): Matrix {
  return { rows, cols, data: new Float64Array(data) }
}
