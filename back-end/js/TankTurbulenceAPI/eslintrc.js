module.exports = {
  env: {
    node: true,
    es2021: true,
    mocha: true
  },
  extends: [
    'eslint:recommended'
  ],
  parserOptions: {
    ecmaVersion: 12,
    sourceType: 'module'
  },
  rules: {
    // 错误规则
    'no-console': 'warn',
    'no-debugger': 'error',
    'no-unused-vars': ['error', { argsIgnorePattern: '^_' }],
    'no-undef': 'error',
    'no-redeclare': 'error',
    
    // 代码风格
    'indent': ['error', 2],
    'quotes': ['error', 'single'],
    'semi': ['error', 'always'],
    'comma-dangle': ['error', 'never'],
    'no-trailing-spaces': 'error',
    'eol-last': 'error',
    
    // 最佳实践
    'eqeqeq': ['error', 'always'],
    'curly': ['error', 'all'],
    'no-eval': 'error',
    'no-implied-eval': 'error',
    'no-new-func': 'error',
    'no-script-url': 'error',
    
    // 变量声明
    'no-var': 'error',
    'prefer-const': 'error',
    'no-unused-expressions': 'error',
    
    // 函数规则
    'func-style': ['error', 'expression'],
    'no-loop-func': 'error',
    'prefer-arrow-callback': 'error',
    
    // 对象和数组
    'object-shorthand': 'error',
    'prefer-template': 'error',
    'array-callback-return': 'error',
    
    // 异步代码
    'no-async-promise-executor': 'error',
    'require-await': 'error',
    
    // 安全规则
    'no-implied-eval': 'error',
    'no-new-func': 'error',
    'no-script-url': 'error'
  },
  globals: {
    // 测试环境全局变量
    'describe': 'readonly',
    'it': 'readonly',
    'before': 'readonly',
    'beforeEach': 'readonly',
    'after': 'readonly',
    'afterEach': 'readonly',
    'expect': 'readonly',
    'assert': 'readonly',
    'chai': 'readonly',
    'mocha': 'readonly'
  },
  ignorePatterns: [
    'node_modules/',
    'coverage/',
    'test-reports/',
    '*.min.js'
  ]
}; 