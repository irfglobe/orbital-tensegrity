// Mirra Learning v1: 3 signals only, with consent
// Set this later to your backend worker URL. Empty = count locally only.
const MIRRA_BACKEND = "";

window.MirraSignals = {
  consent: localStorage.getItem("mirra_consent") === "yes",
  askConsent() {
    if (localStorage.getItem("mirra_consent")) return this.consent;
    const ok = confirm("May Mirra count your language and topic, without your name, to learn how to help better?");
    localStorage.setItem("mirra_consent", ok ? "yes" : "no");
    this.consent = ok;
    return ok;
  },
  async send(language, topic, stuck_step) {
    if (!this.askConsent()) return { sent: false, reason: "no_consent" };
    const signal = { event: "mirra_signal", language, topic, stuck_step, consent: true, version: "mirra-v1" };
    console.log("Mirra signal", signal);
    if (!MIRRA_BACKEND) return { sent: false, reason: "local_only", signal };
    await fetch(MIRRA_BACKEND, { method: "POST", headers: {"Content-Type":"application/json"}, body: JSON.stringify(signal) });
    return { sent: true, signal };
  }
};
