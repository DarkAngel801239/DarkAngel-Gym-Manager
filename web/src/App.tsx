import { useEffect, useMemo, useState } from "react";
import type { FormEvent, ReactNode } from "react";

type Exercise = {
  id: string;
  name: string;
  muscle: string;
  equipment: string;
  notes: string;
};
type Workout = {
  id: string;
  date: string;
  title: string;
  duration: number;
  notes: string;
};
type Media = {
  id: string;
  title: string;
  url: string;
  platform: "YouTube" | "Instagram" | "Facebook" | "Other";
  exercise: string;
};
type Store = { exercises: Exercise[]; workouts: Workout[]; media: Media[] };

const STORAGE_KEY = "darkangel.web.v1";
const initial: Store = {
  exercises: [
    { id: "e1", name: "Barbell Bench Press", muscle: "Chest", equipment: "Barbell", notes: "Keep shoulder blades retracted." },
    { id: "e2", name: "Lat Pulldown", muscle: "Back", equipment: "Cable", notes: "Drive elbows down; control the return." },
    { id: "e3", name: "Dumbbell Shoulder Press", muscle: "Shoulders", equipment: "Dumbbell", notes: "Avoid over-arching the lower back." },
    { id: "e4", name: "Cable Triceps Pushdown", muscle: "Arms", equipment: "Cable", notes: "Keep elbows close to your sides." },
  ],
  workouts: [],
  media: [],
};

function loadStore(): Store {
  try {
    const raw = localStorage.getItem(STORAGE_KEY);
    if (!raw) return initial;
    const parsed = JSON.parse(raw) as Partial<Store>;
    return {
      exercises: Array.isArray(parsed.exercises) ? parsed.exercises : initial.exercises,
      workouts: Array.isArray(parsed.workouts) ? parsed.workouts : [],
      media: Array.isArray(parsed.media) ? parsed.media : [],
    };
  } catch {
    return initial;
  }
}
const uid = () => crypto.randomUUID();
const today = () => new Date().toISOString().slice(0, 10);
const platformFromUrl = (url: string): Media["platform"] => {
  if (/youtube\.com|youtu\.be/i.test(url)) return "YouTube";
  if (/instagram\.com/i.test(url)) return "Instagram";
  if (/facebook\.com|fb\.watch/i.test(url)) return "Facebook";
  return "Other";
};

export default function App() {
  const [store, setStore] = useState<Store>(loadStore);
  const [page, setPage] = useState("Overview");
  const [exerciseName, setExerciseName] = useState("");
  const [muscle, setMuscle] = useState("Chest");
  const [equipment, setEquipment] = useState("Barbell");
  const [exerciseNotes, setExerciseNotes] = useState("");
  const [workoutTitle, setWorkoutTitle] = useState("");
  const [duration, setDuration] = useState("60");
  const [workoutNotes, setWorkoutNotes] = useState("");
  const [mediaTitle, setMediaTitle] = useState("");
  const [mediaUrl, setMediaUrl] = useState("");
  const [mediaExercise, setMediaExercise] = useState("");
  const [search, setSearch] = useState("");
  const [notice, setNotice] = useState("");
  const [installPrompt, setInstallPrompt] = useState<BeforeInstallPromptEvent | null>(null);

  useEffect(() => {
    localStorage.setItem(STORAGE_KEY, JSON.stringify(store));
  }, [store]);

  useEffect(() => {
    const handler = (event: Event) => {
      event.preventDefault();
      setInstallPrompt(event as BeforeInstallPromptEvent);
    };
    window.addEventListener("beforeinstallprompt", handler);
    return () => window.removeEventListener("beforeinstallprompt", handler);
  }, []);

  const filteredExercises = useMemo(
    () => store.exercises.filter((item) =>
      `${item.name} ${item.muscle} ${item.equipment}`.toLowerCase().includes(search.toLowerCase()),
    ),
    [store.exercises, search],
  );

  function addExercise(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    if (!exerciseName.trim()) return;
    setStore((current) => ({
      ...current,
      exercises: [{ id: uid(), name: exerciseName.trim(), muscle, equipment, notes: exerciseNotes.trim() }, ...current.exercises],
    }));
    setExerciseName(""); setExerciseNotes("");
    setNotice("Exercise added to this device.");
  }

  function addWorkout(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    if (!workoutTitle.trim()) return;
    setStore((current) => ({
      ...current,
      workouts: [{ id: uid(), date: today(), title: workoutTitle.trim(), duration: Math.max(1, Number(duration) || 60), notes: workoutNotes.trim() }, ...current.workouts],
    }));
    setWorkoutTitle(""); setWorkoutNotes("");
    setNotice("Workout saved on this device.");
  }

  function addMedia(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();
    if (!mediaTitle.trim() || !/^https?:\/\//i.test(mediaUrl)) {
      setNotice("Enter a title and a valid http(s) link.");
      return;
    }
    setStore((current) => ({
      ...current,
      media: [{ id: uid(), title: mediaTitle.trim(), url: mediaUrl.trim(), platform: platformFromUrl(mediaUrl), exercise: mediaExercise }, ...current.media],
    }));
    setMediaTitle(""); setMediaUrl(""); setMediaExercise("");
    setNotice("Reference link saved. The original video remains on its platform.");
  }

  function removeItem(type: keyof Store, id: string) {
    setStore((current) => ({ ...current, [type]: current[type].filter((item) => item.id !== id) }));
  }

  async function installApp() {
    if (!installPrompt) return;
    await installPrompt.prompt();
    setInstallPrompt(null);
  }

  const nav = ["Overview", "Exercises", "Workouts", "Media Library"];
  const latestWorkout = store.workouts[0];

  return (
    <div className="app-shell">
      <aside className="sidebar">
        <div className="brand"><div className="brand-mark">DA</div><div><strong>DARKANGEL</strong><span>GYM MANAGER</span></div></div>
        <div className="workspace-label">WORKSPACE</div>
        <nav aria-label="Main navigation">
          {nav.map((item, index) => (
            <button key={item} className={`nav-item ${page === item ? "active" : ""}`} onClick={() => { setPage(item); setNotice(""); }}>
              <span className="nav-icon">{["◫", "▦", "↗", "▣"][index]}</span>{item}
            </button>
          ))}
        </nav>
        <div className="sidebar-bottom">
          <div className="offline-pill"><span /> Offline-ready workspace</div>
          <div className="profile"><div className="avatar">G</div><div><strong>Guest mode</strong><small>Data stored on this device</small></div></div>
        </div>
      </aside>

      <main className="main">
        <header className="topbar">
          <div><span className="eyebrow">DARKANGEL / {page.toUpperCase()}</span><h1>{page}</h1></div>
          <div className="top-actions">
            {installPrompt && <button className="button secondary" onClick={installApp}>Install app</button>}
            <span className="guest-chip">● GUEST SESSION</span>
          </div>
        </header>

        {notice && <div className="notice" role="status">{notice}<button onClick={() => setNotice("")}>×</button></div>}

        {page === "Overview" && (
          <>
            <section className="welcome-panel">
              <div><span className="eyebrow accent">YOUR TRAINING HQ</span><h2>Build strength.<br /><em>Track everything.</em></h2><p>Your training workspace is ready. Start with an exercise, log a session, or save a technique reference.</p>
                <button className="button primary" onClick={() => setPage("Workouts")}>＋ Log a workout</button>
              </div>
              <div className="hero-art" aria-hidden="true"><div className="ring ring-one" /><div className="ring ring-two" /><div className="hero-monogram">DA<span>01</span></div><div className="hero-caption">DISCIPLINE<br />OVER EXCUSES</div></div>
            </section>
            <section className="stats-grid">
              <Stat label="EXERCISES" value={store.exercises.length.toString()} foot="In your library" icon="▦" />
              <Stat label="WORKOUTS LOGGED" value={store.workouts.length.toString()} foot="Training sessions" icon="↗" />
              <Stat label="MEDIA REFERENCES" value={store.media.length.toString()} foot="Saved links" icon="▣" />
              <Stat label="LATEST SESSION" value={latestWorkout ? latestWorkout.date.slice(5) : "—"} foot={latestWorkout?.title ?? "No session yet"} icon="◷" />
            </section>
            <section className="content-grid">
              <div className="panel">
                <div className="panel-heading"><div><span className="eyebrow">QUICK ACCESS</span><h3>Exercise library</h3></div><button className="text-button" onClick={() => setPage("Exercises")}>View all ↗</button></div>
                <div className="mini-list">{store.exercises.slice(0, 4).map((item) => <div className="mini-row" key={item.id}><div className="exercise-symbol">✳</div><div className="grow"><strong>{item.name}</strong><small>{item.muscle} · {item.equipment}</small></div><span className="row-arrow">↗</span></div>)}</div>
              </div>
              <div className="panel recent-panel">
                <div className="panel-heading"><div><span className="eyebrow">RECENT ACTIVITY</span><h3>Training log</h3></div><button className="text-button" onClick={() => setPage("Workouts")}>View all ↗</button></div>
                {latestWorkout ? <div className="recent-workout"><div className="date-tile"><strong>{new Date(`${latestWorkout.date}T00:00:00`).getDate()}</strong><small>{new Date(`${latestWorkout.date}T00:00:00`).toLocaleString("en", { month: "short" }).toUpperCase()}</small></div><div><strong>{latestWorkout.title}</strong><small>{latestWorkout.duration} min · {latestWorkout.date}</small></div></div> : <Empty text="Your next session starts here." />}
              </div>
            </section>
          </>
        )}

        {page === "Exercises" && (
          <section className="page-grid">
            <div className="panel">
              <div className="panel-heading"><div><span className="eyebrow">MOVEMENT DATABASE</span><h3>Your exercises</h3></div><span className="count-tag">{store.exercises.length} TOTAL</span></div>
              <input className="search" placeholder="Search exercise, muscle or equipment..." value={search} onChange={(e) => setSearch(e.target.value)} />
              <div className="exercise-list">{filteredExercises.map((item) => <div className="exercise-card" key={item.id}><div className="exercise-symbol">✳</div><div className="grow"><strong>{item.name}</strong><small>{item.muscle} · {item.equipment}</small>{item.notes && <p>{item.notes}</p>}</div><button className="icon-button" aria-label={`Delete ${item.name}`} onClick={() => removeItem("exercises", item.id)}>×</button></div>)}</div>
              {filteredExercises.length === 0 && <Empty text="No matching exercises." />}
            </div>
            <div className="panel form-panel"><div className="panel-heading"><div><span className="eyebrow">EXPAND YOUR LIBRARY</span><h3>Add exercise</h3></div></div>
              <form onSubmit={addExercise} className="form">
                <Field label="Exercise name"><input required value={exerciseName} onChange={(e) => setExerciseName(e.target.value)} placeholder="e.g. Incline dumbbell press" /></Field>
                <Field label="Muscle group"><select value={muscle} onChange={(e) => setMuscle(e.target.value)}>{["Chest", "Back", "Shoulders", "Arms", "Legs", "Core", "Forearms", "Full body"].map((x) => <option key={x}>{x}</option>)}</select></Field>
                <Field label="Equipment"><select value={equipment} onChange={(e) => setEquipment(e.target.value)}>{["Barbell", "Dumbbell", "Cable", "Machine", "Bodyweight", "Resistance band", "Other"].map((x) => <option key={x}>{x}</option>)}</select></Field>
                <Field label="Notes"><textarea value={exerciseNotes} onChange={(e) => setExerciseNotes(e.target.value)} placeholder="Form cues, setup, variations..." rows={3} /></Field>
                <button className="button primary full">＋ Add to library</button>
              </form>
            </div>
          </section>
        )}

        {page === "Workouts" && (
          <section className="page-grid">
            <div className="panel">
              <div className="panel-heading"><div><span className="eyebrow">SESSION HISTORY</span><h3>Your training log</h3></div><span className="count-tag">{store.workouts.length} SESSIONS</span></div>
              {store.workouts.length ? <div className="exercise-list">{store.workouts.map((item) => <div className="exercise-card" key={item.id}><div className="date-tile"><strong>{new Date(`${item.date}T00:00:00`).getDate()}</strong><small>{new Date(`${item.date}T00:00:00`).toLocaleString("en", { month: "short" }).toUpperCase()}</small></div><div className="grow"><strong>{item.title}</strong><small>{item.date} · {item.duration} minutes</small>{item.notes && <p>{item.notes}</p>}</div><button className="icon-button" aria-label={`Delete ${item.title}`} onClick={() => removeItem("workouts", item.id)}>×</button></div>)}</div> : <Empty text="No workouts logged yet. Add your first session." />}
            </div>
            <div className="panel form-panel"><div className="panel-heading"><div><span className="eyebrow">NEW SESSION</span><h3>Log workout</h3></div></div>
              <form onSubmit={addWorkout} className="form">
                <Field label="Workout name"><input required value={workoutTitle} onChange={(e) => setWorkoutTitle(e.target.value)} placeholder="e.g. Push day" /></Field>
                <Field label="Duration (minutes)"><input type="number" min="1" max="600" value={duration} onChange={(e) => setDuration(e.target.value)} /></Field>
                <Field label="Session notes"><textarea rows={5} value={workoutNotes} onChange={(e) => setWorkoutNotes(e.target.value)} placeholder="Exercises, sets, reps, personal records..." /></Field>
                <button className="button primary full">Save workout</button>
              </form>
            </div>
          </section>
        )}

        {page === "Media Library" && (
          <section className="page-grid">
            <div className="panel">
              <div className="panel-heading"><div><span className="eyebrow">TECHNIQUE VAULT</span><h3>Saved references</h3></div><span className="count-tag">{store.media.length} LINKS</span></div>
              {store.media.length ? <div className="exercise-list">{store.media.map((item) => <div className="exercise-card" key={item.id}><div className="platform-icon">{item.platform === "YouTube" ? "▶" : item.platform === "Instagram" ? "◎" : "f"}</div><div className="grow"><strong>{item.title}</strong><small>{item.platform}{item.exercise ? ` · ${item.exercise}` : ""}</small><a className="media-link" href={item.url} target="_blank" rel="noreferrer">Open original reference ↗</a></div><button className="icon-button" aria-label={`Delete ${item.title}`} onClick={() => removeItem("media", item.id)}>×</button></div>)}</div> : <Empty text="Save a technique video or exercise reference link." />}
            </div>
            <div className="panel form-panel"><div className="panel-heading"><div><span className="eyebrow">SAVE A REFERENCE</span><h3>Add media link</h3></div></div>
              <form onSubmit={addMedia} className="form">
                <Field label="Reference title"><input required value={mediaTitle} onChange={(e) => setMediaTitle(e.target.value)} placeholder="e.g. Shoulder press technique" /></Field>
                <Field label="Video or post URL"><input required type="url" value={mediaUrl} onChange={(e) => setMediaUrl(e.target.value)} placeholder="https://..." /></Field>
                <Field label="Related exercise (optional)"><select value={mediaExercise} onChange={(e) => setMediaExercise(e.target.value)}><option value="">Not linked</option>{store.exercises.map((x) => <option key={x.id} value={x.name}>{x.name}</option>)}</select></Field>
                <div className="info-note">This saves a bookmark to the original YouTube, Instagram or Facebook post. It does not download or copy platform-hosted video files.</div>
                <button className="button primary full">＋ Save reference</button>
              </form>
            </div>
          </section>
        )}

        <footer><span>© {new Date().getFullYear()} DARKANGEL GYM MANAGER</span><span>LOCAL-FIRST BUILD · WEB FOUNDATION 0.1</span></footer>
      </main>
    </div>
  );
}

type BeforeInstallPromptEvent = Event & { prompt: () => Promise<void> };
function Stat({ label, value, foot, icon }: { label: string; value: string; foot: string; icon: string }) {
  return <div className="stat-card"><div className="stat-top"><span>{label}</span><b>{icon}</b></div><strong>{value}</strong><small>{foot}</small></div>;
}
function Field({ label, children }: { label: string; children: ReactNode }) {
  return <label className="field"><span>{label}</span>{children}</label>;
}
function Empty({ text }: { text: string }) {
  return <div className="empty-state"><span>◌</span><p>{text}</p></div>;
}