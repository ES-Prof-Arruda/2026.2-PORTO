import { defineConfig, loadEnv } from 'vite'
import react from '@vitejs/plugin-react'

export default defineConfig(({ mode }) => {
  const env = loadEnv(mode, process.cwd(), '')
const lummiTarget = env.VITE_LUMMI_API_TARGET || 'http://192.168.0.5'
  return {
    plugins: [react()],
    server: {
      host: '0.0.0.0',
      proxy: {
        '/api': {
          target: lummiTarget,
          changeOrigin: true,
        },
      },
    },
  }
})
