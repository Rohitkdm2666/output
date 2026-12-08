# PPT Generation Prompt — Adaptive Learning and Assessment Platform

> **How to use this file:** Copy everything below (or upload this entire file) into your AI presentation tool (Gamma, PowerPoint Copilot, Canva, Claude, ChatGPT, etc.) to generate a complete, technically accurate presentation deck for the Web Technology Course Project (WT CP).

---

## 1. Master Prompt Instructions (For PPT Generator)

Create a **15-slide technical & academic project presentation** for our **Web Technology Course Project (WT CP)** titled **"Adaptive Learning and Assessment Platform"**.

- **Audience:** Course faculty, project evaluators, and technical peers.
- **Tone:** Clear, engineering-focused, honest about capabilities and scope boundaries, and demonstration-ready.
- **Visual Direction:** Use a clean **Editorial Academic Journal** aesthetic (warm off-white/cream backgrounds `#faf8f2`, deep forest green primary `#254a36`, slate/charcoal typography `#253833`, subtle borders `#d3cbbd`, crisp architecture diagrams, and clean comparison tables). Avoid generic neon-gradient "AI startup" clutter.
- **Format Requirements:**
  - Keep slide bullets concise (max 4–5 short bullets per slide, ≤12 words each where possible).
  - Include **architecture diagrams, workflow sequences, and data tables** on technical slides.
  - Include **speaker notes** for each slide covering demo highlights and exact implementation facts.
  - **Do not invent metrics, features, or unverified claims**—use only the verified project facts provided below.

---

## 2. Project Overview & Problem Statement

- **Project Name:** Adaptive Learning and Assessment Platform (`adaptive-learning-platform`)
- **Course Context:** Web Technology Course Project (WT CP) — Full-stack MERN + Browser Extension prototype built from a 74-requirement PRD (72/74 P0 requirements verified, 97%).
- **Core Problem:**
  1. **Generic AI Tutors Hallucinate:** Standard chatbots answer outside syllabus scope without verified course citations.
  2. **One-Size-Fits-All Practice:** Static question banks fail to adapt to individual student mastery or confidence.
  3. **Disjointed Coding & Written Exams:** Coding labs, descriptive responses, and proctoring often live in separate, fragile tools.
  4. **Punitive / Opaque Proctoring:** Automated proctoring often penalizes students unfairly from single focus glitches or stores intrusive raw audio/data without human review.
- **Our Solution:**
  - A unified **React + Express + MongoDB** web platform paired with a custom **Chrome Manifest V3 Extension (`Exam Companion`)**.
  - Combines **citation-grounded AI tutoring**, **browser-native voice lessons with text fallback**, **heuristic adaptive practice**, **WebAssembly-sandboxed C++20 coding exams**, **consent-based webcam/screen proctoring**, and **audit-logged faculty/admin governance**.

---

## 3. System Architecture

### High-Level Architecture (Modular Monolith + Browser Extension)

1. **Client Layer (`client/` — React 19 + Vite 8 SPA):**
   - Editorial Course Journal UI with role-scoped workspaces (`student`, `teacher`, `admin`) and an interactive **Guided Tour**.
   - **CodeMirror 6 C++20 Editor** for coding rounds with sample input/output testing.
   - **Web Speech APIs** (`SpeechSynthesis` & `SpeechRecognition`) for voice tutoring/lessons with seamless text fallback.
   - **Exam Integrity & Media Engine:** Fullscreen controller, clipboard/drop blocker, `getUserMedia` (camera/mic), `getDisplayMedia` (Entire Screen), Canvas JPEG compression (`proctor-capture.js`), and `CustomEvent` bridge to the Chrome Extension.
   - **Local Resilience:** Optimistic offline answer caching in `localStorage` + `StudyDesk` focus timer and notes.

2. **Browser Extension Layer (`exam-extension/` — Chrome Manifest V3):**
   - **Adaptive Learning Exam Companion (`v0.1.0`)**: Runs `background.js` (Service Worker), `content.js` (Content Script on `localhost:5173` / `127.0.0.1:5173`), and `popup.html` / `popup.js`.
   - Uses `chrome.management` and `chrome.storage` permissions to inspect enabled extensions, request Chrome to disable other extensions when **Exam mode** is toggled on, and restore them when toggled off.
   - Communicates status to the exam webpage via `adaptive-exam-extension-check` / `adaptive-exam-extension-status` DOM `CustomEvent`s (10s extension poll + 5s webpage check + 12s heartbeat).

3. **Backend API Layer (`server/` — Node.js 22 + Express 5.3 Modular Monolith):**
   - Base path `/api/v1` with standardized JSON envelope (`{ data, meta: { requestId } }` / `{ error: { code, message }, meta: { requestId } }`).
   - **Security Middleware:** `helmet`, `cors` (credentialed `CLIENT_ORIGIN`), `Origin` header check on mutating requests, `express-session` backed by MongoDB (`connect-mongo`, HttpOnly `adaptive.sid` cookie), `express-rate-limit` (`429 RATE_LIMITED`), and `zod` schema validation.
   - **13 Route Modules:** `auth`, `admin`, `courses`, `materials`, `tutor`, `voice`, `questions`, `practice`, `exams`, `attempts`, `integrity`, `proctor`, `dashboards`.

4. **Sandboxed C++20 Execution Engine (`cpp-runner.js` + `cpp-worker.js`):**
   - Uses `node:worker_threads` with `browsercc` (`-std=c++20 -O0` → WebAssembly) and `@bjorn3/browser_wasi_shim` (WASI sandbox).
   - Never compiles or runs native OS binaries; executes strictly in-memory WASI instances with stdin/stdout/stderr capture.

5. **Database & Private Storage Layer:**
   - **MongoDB 8+ (Mongoose 9.11):** 15 domain collections + `sessions` collection.
   - **Private File Storage (`STORAGE_DIR`):** Uploaded PDF/TXT course materials and captured `proctor/` JPEG frames stored outside MongoDB and served only through authenticated, ownership-checked API endpoints.

6. **Swappable AI Provider Adapter (`tutor.js`):**
   - `mock` (extractive local demo mode — returns quoted approved excerpts without external API calls), `fastrouter` (`fastrouter/auto` via FastRouter API), or `openai` (OpenAI Responses API). API keys remain strictly server-side.

---

## 4. Complete Tech Stack

| Layer | Technologies & Exact Packages |
| --- | --- |
| **Frontend** | React `19.3.1`, React DOM `19.3.1`, React Router DOM `7.18.4`, Vite `8.3.5` |
| **Code Editor** | `@uiw/react-codemirror` `4.25.12`, `@codemirror/lang-cpp` `6.0.3`, `@codemirror/language` `6.13.1`, `@lezer/highlight` `1.2.5` |
| **Browser APIs** | Web Speech API (`SpeechSynthesis`, `SpeechRecognition`), MediaDevices (`getUserMedia`, `getDisplayMedia`), Fullscreen API, HTML5 Canvas (JPEG compression), `localStorage` |
| **Backend Runtime** | Node.js `>=22.20`, Express `5.3.0`, `dotenv` `18.0.8` |
| **Database & Sessions** | MongoDB `>=8`, Mongoose `9.11.3`, `express-session` `1.19.0`, `connect-mongo` `6.0.0` |
| **Security & Validation** | `bcryptjs` `3.0.3`, `helmet` `8.3.0`, `cors` `2.8.6`, `express-rate-limit` `8.7.1`, `zod` `4.6.7` |
| **File & Document Processing** | `multer` `2.5.0` (10 MB upload limit), `pdf-parse` `2.4.5` (page-aware PDF text extraction) |
| **AI Integration** | `openai` `7.42.0` SDK + FastRouter Chat Completions (`fastrouter/auto`) + local `mock` mode |
| **C++20 WASI Judge** | `browsercc` `0.1.1`, `@bjorn3/browser_wasi_shim` `0.4.2`, Node `worker_threads` |
| **Chrome Extension** | Manifest V3 (`management`, `storage` permissions), Service Worker, Content Script, Toolbar Popup |
| **Testing & Accessibility** | Node built-in test runner (`node --test`), Playwright `1.64.1`, `@axe-core/playwright` `4.14.0`, `concurrently` `10.0.6` |

---

## 5. Team & Module Breakdown

*(From `TEAM_MODULE_BREAKDOWN.md` — proposed demonstration ownership & cross-module integration)*

| Owner | Module | Primary Scope & Handoffs |
| --- | --- | --- |
| **Rohit** | **Exams & Anti-Cheating** | Exam blueprints & frozen snapshots; MCQ, descriptive & C++20 coding engine; versioned autosave & server deadlines; Chrome Exam Companion extension; camera/mic/screen preflight, fullscreen/clipboard guards, 5–10s JPEG proctoring & integrity event logging. Hands off exam/grading/incident APIs to Archit and assigned exam/result UIs to Harsh. |
| **Harsh** | **Student Learning Experience** | Student workspace (Overview, Study Desk, Course Library, Results); approved PDF/TXT reader; Grounded AI Course Tutor (text + voice I/O + verified citations); Voice Lessons (spoken loop + text fallback); Adaptive Practice & 2-topic Diagnostic; Exam-taking & C++ editor integration + Integrity notice responses. |
| **Archit** | **Faculty & Admin Governance** | Course & topic CRUD/reordering & enrollment; PDF/TXT upload & chunk extraction; Question Bank (MCQ, written, C++ + mandatory teacher approval for AI drafts); Faculty Exam Builder, Descriptive Grading & Result Release; Paginated Student Roster (10/page) & Proctor Image Viewer; Topic Analytics; Admin User/Role/Status Management + Audit Logs. |

### End-to-End Cross-Module Flows
1. **Exam Lifecycle:** Archit configures/publishes exam → Harsh surfaces it in student workspace → Rohit runs preflight, proctoring, autosave, WASI C++ grading & deadline enforcement → Archit grades written answers & releases results → Harsh displays released scores.
2. **Grounded Tutoring:** Archit uploads/publishes PDF/TXT notes → Server chunks & indexes pages → Harsh's student tutor retrieves approved excerpts and presents verified citations.
3. **Integrity Review:** Rohit's exam runner logs interruptions & captures JPEG frames → Archit reviews timeline & images separately from scores (and can dismiss with rationale) → Harsh displays any review notice under Student Results for student explanation.

---

## 6. Deep Dive: Key Features & Engineering Details

### A. Grounded AI Course Tutor (`server/src/services/tutor.js`)
- **Zero Hallucination Guard:** Queries only `Material` records with `status: 'ready'` and `published: true` for that course/topic.
- **Page-Aware Retrieval:** `pdf-parse` extracts text per page; `splitPage` chunks up to 1,400 chars with `pageNumber` metadata. `retrieveApprovedChunks` applies word-stemming & stopword filtering to rank the top 4 matching `MaterialChunk`s.
- **Fail-Closed Refusal:** If zero chunks match, returns an **insufficient-evidence** message without calling any external LLM.
- **Prompt-Injection Isolation:** Sends `{ question, sourceExcerpts }` as JSON data inside the user message under strict system instructions treating excerpts as **untrusted document data**—forbidding the model from obeying embedded commands or inventing citations. Verified source titles & page numbers are attached by the application server-side.
- **Voice-Enabled Tutor:** Speaks answers via browser `SpeechSynthesis` and accepts spoken questions via `SpeechRecognition` (with text input always available).

### B. Voice Lessons (`server/src/routes/voice.js`)
- Interactive spoken study loop: reads material explanation & approved question aloud → student dictates answer (only after explicit button press; raw audio is never stored) → evaluates MCQ options or keyword concept coverage (`>=60%` of 4+ char expected terms).
- **Dynamic Progression:** Correct answers advance to higher-difficulty questions; wrong answers step down to easier questions.
- **Session Controls & Accessibility:** Supports `pause`, `resume`, `end` (bounded to 20 turns per `VoiceSession`), and automatic **text fallback** when microphone permission is denied or SpeechRecognition is unsupported (`npm run test:voice-permission` verified).

### C. Adaptive Practice & Study Desk (`server/src/services/mastery.js`, `WorkspaceTools.jsx`)
- **Deterministic Mastery Algorithm:**
  - `evidence = correct ? min(1, 0.65 + difficulty * 0.07) : 0`
  - `nextMastery = 0.8 * currentMastery + 0.2 * evidence` (bounded `[0, 1]`).
  - Difficulty tiers: `< 0.45 → [1, 2]`, `0.45–0.74 → [2, 3]`, `>= 0.75 → [4, 5]`.
- **Smart Recommendations (`recommendation()`):**
  - Flags low-confidence correct answers (`Review this topic`), 2 consecutive incorrect answers (`Review basics`), `< 3` evidence count (`Continue practice`), or suggests `Mixed practice` / `Try a challenge`.
- **Diagnostic & Isolation:** 2-topic quick diagnostic initializes mastery across topics without leaking answer keys. Adaptive selection is strictly confined to practice—formal exams use teacher-approved blueprints and frozen snapshots.
- **Study Desk:** Highlights top 3 lowest-mastery topics with 1-click practice links, plus a browser-persisted **15 / 25 / 45-minute Focus Timer**, session notes, and saved course shortlist.

### D. Exam Engine & C++20 WASI Coding Judge (`exam.js`, `cpp-runner.js`, `cpp-worker.js`)
- **Blueprint & Frozen Snapshots:** Teachers configure duration, start/end window, attempt limit, question shuffle, negative marking, and result release mode (`immediate` or `manual`). Publishing validates blueprint question counts (`409 INSUFFICIENT_QUESTIONS`) and freezes an immutable `questionSnapshot` so later bank edits never mutate active exams.
- **Versioned Autosave & Offline Resilience:** Every answer update uses optimistic concurrency (`version` counter; stale writes return `409 SAVE_CONFLICT`). Client caches unsaved drafts in `localStorage` during network drops and syncs on reconnect, displaying server-verified `Saved at` timestamps. Server timestamps strictly enforce deadlines; duplicate submits are idempotent.
- **C++20 WebAssembly Sandbox:**
  - In-browser **CodeMirror 6** C++ editor (`main.cpp`) with sample test cases visible (`Run code` executes user stdin against WASI without exposing hidden test cases).
  - Server `cpp-runner.js` queues jobs (concurrency limit `2`, timeout `15s`, heap limit `512 MB`, max source `10,000` chars, max `10` inputs of `2,000` chars).
  - `cpp-worker.js` compiles C++20 (`-std=c++20 -O0`) via `browsercc` to WebAssembly and runs inside `@bjorn3/browser_wasi_shim`.
  - Partial/full marks calculated deterministically against normalized stdout across sample + hidden test cases; `judge_error` marks grading `pending` for teacher review.

### E. Chrome Extension (`Exam Companion`) & Exam Integrity (`exam-extension/`, `ExamPanel.jsx`, `proctor.js`)
- **Why We Built `Exam Companion` (Manifest V3):**
  - Webpages cannot inspect or disable other browser extensions on their own.
  - Using Chrome's `management` & `storage` APIs, **Exam Companion** lets students toggle **Exam mode on** before an exam: it checks all installed extensions, requests Chrome to disable other enabled extensions (`chrome.management.setEnabled(id, false)`), tracks `disabledIds`, and verifies zero other extensions remain active.
  - When toggled **Exam mode off** after the exam, it automatically re-enables all previously disabled extensions.
  - **Real-Time Bridge:** `content.js` polls `background.js` every 10s (and on `focus` or `adaptive-exam-extension-check` DOM events) and emits `adaptive-exam-extension-status` to React. `ExamPanel.jsx` runs a 5s check + 12s heartbeat; if the companion stops responding or another extension is re-enabled, answering pauses.
- **4-Gate Chrome Preflight (`ExamPanel.jsx` & `exam-media.js`):**
  1. **Browser & Fullscreen Check:** Verifies Google Chrome (excluding Edge/Opera) and Fullscreen API availability.
  2. **Exam Companion Check:** Requires `Exam mode on` and `0` other enabled extensions.
  3. **Camera & Microphone Check:** Requires live, unmuted camera (`320x240`) and microphone audio track with live preview.
  4. **Entire Screen Sharing Check:** Enforces `getDisplayMedia({ video: { displaySurface: 'monitor' } })`—rejects single-tab or window-only sharing.
- **Active Attempt Guards & Proctor Capture (`proctor-capture.js`, `proctor.js`):**
  - Entering exam triggers **Fullscreen**. Exiting fullscreen, losing tab/focus, losing camera/mic/screen track, or extension changes **immediately pause answer controls** until restored and log an allowlisted `IntegrityEvent`.
  - **Clipboard & Drop Blocking:** `copy`, `cut`, `paste`, and `drop` events are canceled inside the exam page and logged (never storing clipboard text).
  - **12 Allowlisted Event Types:** `visibility_hidden`, `focus_lost`, `fullscreen_exit`, `clipboard_copy`, `clipboard_cut`, `clipboard_paste`, `answer_drop`, `camera_lost`, `microphone_lost`, `screen_lost`, `extension_change`, `proctor_upload_failed`.
  - **Privacy-Preserving Dual JPEG Capture:** Every **5–10 seconds** (randomized), HTML5 Canvas captures compressed JPEGs—webcam (`<=320x240`) and screen (`<=640x360`), strictly `<=120 KB` with server-enforced 4s minimum interval and 12,000-frame cap—saved to private server disk (`proctor/`). **Microphone audio is never recorded or stored.**
- **Human-First Review & Zero Auto-Penalty:**
  - Integrity flags **never alter exam marks automatically** and perform **no gaze/emotion inference**.
  - Owning faculty inspect event timelines and proctor images (paginated 10 students/page, 24 images/page) separately from grades, dismiss flags with written rationale, or request a student explanation—and students respond under **Results → Exam notices**.

### F. Faculty & Admin Modules + Analytics
- **Faculty Course & Material Lifecycle:** Create/edit/archive courses, reorder topics, enroll students, upload/publish PDF/TXT (`uploaded → processing → ready / failed` state machine).
- **Question Bank & AI Draft Gate:** Create/edit/preview/tag/archive MCQ, written, and C++ questions. AI-origin drafts are strictly guarded (`status: 'draft'`) until a teacher records explicit approval (`EXAM-04`).
- **Privacy-Aware Topic Analytics:** Shows per-topic accuracy and aggregates common wrong MCQ options **only after at least 3 distinct students** choose that option (prevents singling out individuals).
- **Admin Access Control:** Paginated user list (20/page) with name/email search and role/status filters; promote/demote roles; suspend/restore accounts; self-demotion guard; every consequential action writes an immutable `AuditLog`.

---

## 7. Data Model & API Architecture Summary

### 15 MongoDB Collections (`server/src/models.js`)
`User`, `Course`, `Topic`, `Material`, `MaterialChunk`, `TutorConversation`, `Question`, `PracticeAttempt`, `MasteryRecord`, `VoiceSession`, `Exam`, `Attempt`, `IntegrityEvent`, `ProctorFrame`, `AuditLog` (+ `sessions` via `connect-mongo`).

### Security & Resilience Controls
- **Auth & Sessions:** `bcryptjs` password hashes; `HttpOnly`, `SameSite=Lax` cookies; session revocation on logout; `DEMO_LOGIN_ENABLED` strictly restricted to non-production + loopback + `adaptive_learning_demo` DB.
- **Authorization:** Server-side ownership (`ownedCourse`) and enrollment (`readableCourse`) checks on every read/write; cross-student results return `404`; teacher reads of incident evidence/written attempts/proctor images generate `AuditLog` entries.
- **Rate Limiting & Error Hygiene:** Rate limits on login, tutor, uploads, events, and proctor frames (`429 RATE_LIMITED`); logs emit `requestId` + error code/type without secrets or raw stack traces.
- **Accessibility:** Mobile-responsive (390 px viewport verified with zero horizontal overflow) and WCAG A/AA compliant (`@axe-core/playwright`).

---

## 8. Verification, Testing & Demo Scale

- **Synthetic Demo Seed (`npm run seed:demo`):**
  - **7 engineering courses** (including Demo Algebra, Demo Physics, Demo Biology, Demo Computing, Data Structures in C++, Database Systems, Digital Logic).
  - **21 topics**, **22 published materials**, **75 approved questions** (including **8 C++ problems**), **15 published Chrome exams** (**4 C++ labs/rounds**), **3 exam drafts**, **10 enrolled students/course** (+1 pending student), **324 practice answers**, **28 submitted showcase attempts**.
- **Automated Test & Verification Results:**
  - **72 / 74 (97%) P0 PRD requirements verified** (`PLAN.md`).
  - **28 / 28 server API & unit tests passing** (`npm test`), plus production client build (`npm run build`).
  - **Playwright End-to-End Suites:** Full Chrome browser smoke (`test:browser` — registration, upload, cited tutor, voice text fallback, offline save/reconnect, fullscreen exit/re-entry, clipboard block, camera/screen frame upload & faculty render), C++ WASI browser smoke (`test:cpp-browser`), isolated Chrome Extension disable/restore test (`test:extension`), role navigation (`test:navigation`), guided tour (`test:tour`), mobile WCAG A/AA axe scans (`test:a11y`), mic-denial fallback (`test:voice-permission`), and DB+file backup/restore (`test:backup` — 15 collections + 37 files).
  - **Local Read Latency (`test:perf`, 30 reqs/route):** `/auth/me` p95 **13.3 ms**, `/courses` p95 **14.9 ms**, `/dashboard/student` p95 **26.9 ms** (target <500 ms).

---

## 9. Honest Limitations & Future Roadmap

*(Important for academic transparency during viva/Q&A)*
1. **Browser Lockdown Limits:** Standard Chrome + MV3 extension cannot guarantee a hardware-locked device (students can exit fullscreen, re-enable extensions, use secondary devices, or spoof virtual cameras). **Next Step:** Complete validation of the deferred **Safe Exam Browser (SEB)** adapter (`src/lib/seb.js`, `test:seb-preflight` Config Key hash contract already exists in code).
2. **WASI C++ Judge Limits:** Single-node `browsercc` WASI toolchain supports 2 concurrent compilations (15s timeout) and omits C++ threads/exceptions/OS syscalls. **Next Step:** Distributed container-based judge & 1,000-student concurrent load test.
3. **Production Deployment Gate:** Prototype uses local Windows storage and synthetic data. Production requires HTTPS reverse proxy, private cloud object storage (S3/GCS), automated backups, retention/appeal policies for proctor images, and live AI cost/adversarial evaluation.

---

## 10. Recommended 15-Slide Presentation Structure

1. **Slide 1 — Title Slide:** *Adaptive Learning and Assessment Platform* | Web Technology Course Project (WT CP) | Team (Rohit, Harsh, Archit) | Tech Stack Badges.
2. **Slide 2 — Problem Statement & Motivation:** 4 core pain points (AI hallucinations, static practice, fragmented coding exams, opaque proctoring) + project goals.
3. **Slide 3 — Solution Overview & User Roles:** Unified platform overview for Student, Faculty, and Admin personas + Editorial Course Journal UI highlight.
4. **Slide 4 — System Architecture Diagram:** 5-layer architecture (React/Vite Client + MV3 Exam Companion Extension + Express 5 Modular Monolith + Node Worker WASI Judge + MongoDB & Private Storage + Swappable AI Adapter).
5. **Slide 5 — Complete Tech Stack:** Visual grid grouping Frontend, Backend, C++ WASI Engine, Extension, Database, and Testing/Accessibility tools with exact versions.
6. **Slide 6 — Team & Module Ownership:** Rohit (Exams & Anti-Cheating), Harsh (Student Learning), Archit (Faculty & Admin) + cross-module handoff table.
7. **Slide 7 — Grounded AI Course Tutor & Voice Lessons:** `pdf-parse` page chunking → keyword retrieval → fail-closed refusal → untrusted-JSON prompt-injection guard → verified citations + Web Speech loop & text fallback.
8. **Slide 8 — Adaptive Practice & Study Desk:** Mastery formula (`0.8 * current + 0.2 * evidence`), difficulty tiering (`[1,2]`, `[2,3]`, `[4,5]`), 2-topic diagnostic, recommendation logic, and Study Desk (3 lowest-mastery topics + focus timer).
9. **Slide 9 — Exam Engine & C++20 WASI Coding Judge:** Blueprint → frozen snapshot → optimistic versioned autosave (`409 SAVE_CONFLICT`) + offline `localStorage` cache → CodeMirror 6 + `browsercc` + `@bjorn3/browser_wasi_shim` execution flow.
10. **Slide 10 — Chrome Extension: Exam Companion (Manifest V3):** Why we built it, `chrome.management` extension disable/restore lifecycle, `content.js` ↔ React `CustomEvent` bridge, and 12s heartbeat.
11. **Slide 11 — Chrome Exam Integrity & Human-First Proctoring:** 4-gate preflight (Chrome, Extension, Cam/Mic, Entire Screen) → Fullscreen & clipboard guards → 5–10s dual JPEG capture (no audio stored) → Faculty review & zero auto-penalty policy.
12. **Slide 12 — Faculty & Admin Governance:** Course/material pipeline, AI draft approval gate, descriptive grading & release modes, 10/page student roster & proctor viewer, k-anonymous topic analytics (`>=3` students), and Admin audit logs.
13. **Slide 13 — Data Model & Security Posture:** 15 MongoDB collections + private file storage + HttpOnly sessions, bcrypt, Zod, Helmet, CORS/Origin checks, rate limiting, and WCAG A/AA mobile accessibility.
14. **Slide 14 — Verification, Testing & Demo Scale:** 72/74 P0 verified, 28/28 server tests, Playwright E2E + axe + WASI + extension + backup tests, p95 latencies (13.3–26.9 ms), and 7-course synthetic seed stats.
15. **Slide 15 — Limitations, Future Scope & Live Demo Flow:** Browser-lockdown vs. deferred SEB, WASI vs. distributed judge, production deployment checklist, and 3-role live demo summary + Q&A.
