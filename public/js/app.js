const domainInput = document.getElementById("domain-input");
const searchBtn = document.getElementById("search-btn");
const validationError = document.getElementById("validation-error");
const resultSection = document.getElementById("result");
const domainPattern = /^([a-z0-9]([a-z0-9-]*[a-z0-9])?\.)+[a-z]{2,}$/i;

function normalizeDomain(value) {
    return value.trim().replace(/^https?:\/\//i, "").replace(/^www\./i, "").toLowerCase();
}

function validateDomain(value) {
    if (!value.trim()) return "Digite um endereço válido";
    const domain = normalizeDomain(value);
    if (domain.includes(" ") || domain.includes("..")) return "Formato de domínio inválido";
    if (!domainPattern.test(domain)) return "Formato de domínio inválido. Ex: umbler.com";
    return null;
}

function formatDate(value) {
    if (!value) return "N/A";
    const n = Number(value);
    const date = Number.isFinite(n) && n > 1e9 ? new Date(n * 1000) : new Date(value);
    return date.toLocaleString("pt-BR");
}

function formatTtl(seconds) {
    if (seconds == null) return "N/A";
    const hours = Math.floor(seconds / 3600);
    const minutes = Math.floor((seconds % 3600) / 60);
    const secs = seconds % 60;
    if (hours > 0) return `${hours}h ${minutes}m ${secs}s`;
    if (minutes > 0) return `${minutes}m ${secs}s`;
    return `${secs}s`;
}

function renderResult(data) {
    const nameServers = (data.nameServers || []).map((ns) => `<li>${ns}</li>`).join("");
    const whoisBlock = data.whoIs ? `<div class="whois"><h3>WHOIS</h3><pre>${data.whoIs}</pre></div>` : "";
    resultSection.innerHTML = `
        <article class="result-card">
            <h2>${data.name ?? "N/A"}</h2>
            <div class="grid">
                <div class="field"><label>IP</label><span>${data.ip ?? "Não encontrado"}</span></div>
                <div class="field"><label>Hospedado em</label><span>${data.hostedAt ?? "Não informado"}</span></div>
                <div class="field"><label>Atualizado em</label><span>${formatDate(data.updatedAt)}</span></div>
                <div class="field"><label>TTL</label><span>${formatTtl(data.ttl)}</span></div>
                <div class="field"><label>ID</label><span>#${data.id ?? "N/A"}</span></div>
            </div>
            ${nameServers ? `<div class="nameservers"><h3>Name Servers</h3><ul>${nameServers}</ul></div>` : ""}
            ${whoisBlock}
        </article>`;
    resultSection.classList.remove("hidden");
}

function renderError(message) {
    resultSection.innerHTML = `<article class="result-card error-card"><strong>Erro:</strong> ${message}</article>`;
    resultSection.classList.remove("hidden");
}

async function searchDomain() {
    const validationMessage = validateDomain(domainInput.value);
    validationError.textContent = validationMessage ?? "";
    validationError.classList.toggle("hidden", !validationMessage);
    domainInput.classList.toggle("invalid", !!validationMessage);
    if (validationMessage) { resultSection.classList.add("hidden"); return; }

    const domain = normalizeDomain(domainInput.value);
    searchBtn.disabled = true;
    searchBtn.textContent = "Pesquisando...";
    try {
        const response = await fetch(`/api/domain/${encodeURIComponent(domain)}`);
        const data = await response.json();
        if (!response.ok) {
            renderError(data.error ?? "Erro ao consultar domínio");
            return;
        }
        renderResult(data);
    } catch {
        renderError("Falha na comunicação com o servidor");
    } finally {
        searchBtn.disabled = false;
        searchBtn.textContent = "Pesquisar";
    }
}

searchBtn.addEventListener("click", searchDomain);
domainInput.addEventListener("keydown", (e) => { if (e.key === "Enter") searchDomain(); });
