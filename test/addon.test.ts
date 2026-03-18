import assert from 'node:assert/strict'
import { describe, it } from 'node:test'

import { matmul, matrix, solve, transpose } from '../src/addon.ts'

describe('transpose', () => {
  it('should transpose a 2x3 matrix', () => {
    const a = matrix(2, 3, [1, 2, 3, 4, 5, 6])
    const result = transpose(a)
    assert.equal(result.rows, 3)
    assert.equal(result.cols, 2)
    assert.deepEqual(Array.from(result.data), [1, 4, 2, 5, 3, 6])
  })
})

describe('matmul', () => {
  it('should multiply 2x3 by 3x2', () => {
    const a = matrix(2, 3, [1, 2, 3, 4, 5, 6])
    const b = matrix(3, 2, [7, 8, 9, 10, 11, 12])
    const result = matmul(a, b)
    assert.equal(result.rows, 2)
    assert.equal(result.cols, 2)
    assert.deepEqual(Array.from(result.data), [58, 64, 139, 154])
  })

  it('should reject dimension mismatch', () => {
    const a = matrix(2, 3, [1, 2, 3, 4, 5, 6])
    const b = matrix(2, 2, [1, 2, 3, 4])
    assert.throws(() => matmul(a, b), /inner dimensions must match/)
  })
})

describe('solve', () => {
  it('should solve a 2x2 system', () => {
    // [2 1; 5 3] * x = [4 3; 7 4] => x = [5 5; -6 -7]
    const a = matrix(2, 2, [2, 1, 5, 3])
    const b = matrix(2, 2, [4, 3, 7, 4])
    const result = solve(a, b)
    assert.equal(result.rows, 2)
    assert.equal(result.cols, 2)
    for (let i = 0; i < result.data.length; i++) {
      assert.ok(Math.abs(result.data[i] - [5, 5, -6, -7][i]) < 1e-10)
    }
  })

  it('should solve identity system', () => {
    const a = matrix(3, 3, [1, 0, 0, 0, 1, 0, 0, 0, 1])
    const b = matrix(3, 1, [3, 5, 7])
    const result = solve(a, b)
    assert.deepEqual(Array.from(result.data), [3, 5, 7])
  })

  it('should reject non-square A', () => {
    const a = matrix(2, 3, [1, 2, 3, 4, 5, 6])
    const b = matrix(2, 1, [1, 2])
    assert.throws(() => solve(a, b), /must be square/)
  })
})
