require('dotenv').config();
class UniversalLLM {
    constructor(config = {}) {
        this.providers = {
            gemini: "https://generativelanguage.googleapis.com/v1beta/models/",
            openrouter: "https://openrouter.ai/api/v1/chat/completions",
            ollama: "http://localhost:11434/api/generate"
        };
        this.apiKey = config.apiKey || null;
    }

    async call(provider, model, prompt) {
        if (!this.providers[provider]) {
            throw new Error("Invalid provider. Allowed: gemini, openrouter, ollama");
        }

        switch (provider) {
            case 'gemini':
                return this._callGemini(model, prompt);
            case 'openrouter':
                return this._callOpenRouter(model, prompt);
            case 'ollama':
                return this._callOllama(model, prompt);
        }
    }

    // Internal Provider Logic 

    async _callGemini(model, prompt) {
        const url = `${this.providers.gemini}${model}:generateContent?key=${this.apiKey}`;
        const response = await fetch(url, {
            method: "POST",
            body: JSON.stringify({ contents: [{ parts: [{ text: prompt }] }] })
        });
        const data = await response.json();
        return data.candidates[0].content.parts[0].text;
    }

    async _callOpenRouter(model, prompt) {
        const response = await fetch(this.providers.openrouter, {
            method: "POST",
            headers: {
                "Authorization": `Bearer ${this.apiKey}`,
                "Content-Type": "application/json"
            },
            body: JSON.stringify({
                model: model,
                messages: [{ role: "user", content: prompt }]
            })
        });
        const data = await response.json();
        return data.choices[0].message.content;
    }

    async _callOllama(model, prompt) {
        const response = await fetch(this.providers.ollama, {
            method: "POST",
            body: JSON.stringify({ model: model, prompt: prompt, stream: false })
        });
        const data = await response.json();
        return data.response;
    }
}

export default UniversalLLM;
