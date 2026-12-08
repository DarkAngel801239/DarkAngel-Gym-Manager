# DarkAngel Gym Manager — Web foundation

This is a separate web client. The existing C++/Qt6 desktop application is not modified.

## Current milestone

- Responsive dashboard and navigation
- Guest mode (no account required)
- Exercise library: add, search and remove
- Workout log: add and remove sessions
- Media reference library: save YouTube, Instagram and Facebook URLs
- Local-first storage using browser `localStorage`
- Basic PWA shell caching for offline app loading

## Run locally

Requires Node.js 20.19+ or 22.12+.

```bash
npm install
npm run dev
```

Open the local URL printed by Vite.

Production build:

```bash
npm run build
npm run preview
```

## Deploy frontend to Vercel

1. Import the Git repository into Vercel.
2. Set the project Root Directory to `web`.
3. Framework preset: Vite.
4. Build command: `npm run build`.
5. Output directory: `dist`.
6. No environment variables are needed for this local-only milestone.

## Important boundaries

This milestone stores guest data only in the current browser profile. It does not yet sync between devices, provide account authentication, or connect to the PostgreSQL backend. Browser storage can be cleared by the user or browser. Do not store passwords, payment details, or sensitive personal information here.

The media library stores links only. It does not download videos from YouTube, Instagram, or Facebook. Platform-hosted media remains on the original service.

## Planned next milestones

1. Connect the existing PostgreSQL backend through a documented API contract.
2. Add optional account registration and sign-in; keep guest mode available.
3. Add reliable offline write queue and conflict-aware synchronization.
4. Add workout sets, reps, load, personal records and progress charts.
5. Add automated tests, deployment preview checks and production monitoring.

## Repository layout

```text
/
├── CMakeLists.txt       # Existing C++/Qt desktop build
├── gui/                 # Existing desktop GUI
├── include/             # Existing C++ headers
├── src/                 # Existing C++ sources
└── web/                 # This Vite/React web client
```
