import { matmul, matrix, solve, transpose } from './addon.ts'
import iris from './iris.json' with { type: 'json' }

// Simple classifier on the Iris dataset using our native addon for matrix operations
const n = iris.samples.length
const numFeatures = iris.featureNames.length
const numClasses = iris.labelNames.length

// Build design matrix X (n x 5) (4 features + intercept)
const xData: number[] = []
for (const { features } of iris.samples) {
  xData.push(1, ...features)
}
const X = matrix(n, numFeatures + 1, xData)

// Build one-hot target matrix Y (n x 3)
const yData: number[] = []
for (const { label } of iris.samples) {
  for (let c = 0; c < numClasses; c++) {
    yData.push(label === c ? 1 : 0)
  }
}
const Y = matrix(n, numClasses, yData)

// OLS: beta = solve(X'X, X'Y)
const Xt = transpose(X)
const XtX = matmul(Xt, X)
const XtY = matmul(Xt, Y)
const beta = solve(XtX, XtY)

// Predict and evaluate
const predictions = matmul(X, beta)
let correct = 0
for (let i = 0; i < n; i++) {
  let bestClass = 0
  let bestScore = -Infinity
  for (let c = 0; c < numClasses; c++) {
    const score = predictions.data[i * numClasses + c]
    if (score > bestScore) {
      bestScore = score
      bestClass = c
    }
  }
  if (bestClass === iris.samples[i].label) {
    correct++
  }
}

// Output results
const accuracy = correct / n
console.log(`Iris OLS Classifier`)
console.log(`  Accuracy: ${correct}/${n} (${(accuracy * 100).toFixed(1)}%)`)
const coeffLabels = ['intercept', ...iris.featureNames]
const labelWidth = Math.max(...coeffLabels.map((s: string) => s.length))
console.log(`Coefficients:`)
for (let c = 0; c < numClasses; c++) {
  console.log(`  ${iris.labelNames[c]}:`)
  for (let j = 0; j < numFeatures + 1; j++) {
    const val = beta.data[j * numClasses + c]
    console.log(`    ${coeffLabels[j].padEnd(labelWidth)} ${val >= 0 ? '+' : ''}${val.toFixed(4)}`)
  }
}
