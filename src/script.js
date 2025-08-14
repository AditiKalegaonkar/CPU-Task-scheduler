document.addEventListener("DOMContentLoaded", () => {
    // Helper to get elements
    const $ = (selector) => document.querySelector(selector);

    // UI Elements
    const elements = {
        taskCount: $("#taskCount"),
        minBurst: $("#minBurst"),
        maxBurst: $("#maxBurst"),
        priorityEnabled: $("#priorityEnabled"),
        submitBtn: $("#submitBtn"),
        outputDiv: $("#output"),
        statusDiv: $("#status"),
        configOutputSection: $("#config-output-section"),
        configOutput: $("#config-output"),
        copyBtn: $("#copyBtn"),
    };

    let pollingInterval;

    // --- Event Listeners ---
    document.querySelectorAll('input[type="range"]').forEach(slider => {
        slider.oninput = e => $(`#${e.target.dataset.valueId}`).textContent = e.target.value;
    });
    elements.submitBtn.addEventListener("click", handleSubmission);
    elements.copyBtn.addEventListener("click", copyConfigToClipboard);

    // --- Functions ---
    function handleSubmission() {
        toggleUI(false);
        if (pollingInterval) clearInterval(pollingInterval);

        const config = {
            task_count: parseInt(elements.taskCount.value, 10),
            burst_time_range: {
                min: parseInt(elements.minBurst.value, 10),
                max: parseInt(elements.maxBurst.value, 10)
            },
            priority_enabled: elements.priorityEnabled.checked
        };

        elements.configOutput.value = JSON.stringify(config, null, 4);
        elements.configOutputSection.style.display = "block";
        elements.statusDiv.textContent = "Now, copy the config, paste it into config.json, and run your executable.";
        elements.outputDiv.innerHTML = '<p>Waiting for scheduler results...</p>';
        pollForOutput();
    }

    function copyConfigToClipboard() {
        navigator.clipboard.writeText(elements.configOutput.value).then(() => {
            elements.copyBtn.textContent = 'Copied!';
            setTimeout(() => elements.copyBtn.textContent = 'Copy Configuration', 2000);
        });
    }

    function pollForOutput() {
        let attempts = 0;
        pollingInterval = setInterval(async () => {
            try {
                const response = await fetch(`output.json?t=${new Date().getTime()}`);
                if (response.ok) {
                    const data = await response.json();
                    clearInterval(pollingInterval);
                    elements.statusDiv.textContent = "";
                    renderOutput(data);
                    toggleUI(true);
                }
            } catch (error) { /* Expected error until file exists */ }

            if (++attempts > 30) {
                clearInterval(pollingInterval);
                elements.statusDiv.textContent = "Timeout: Could not retrieve scheduler output.";
                toggleUI(true);
            }
        }, 1000);
    }

    function renderOutput(data) {
        if (!Object.keys(data).length) {
            elements.outputDiv.innerHTML = "<p>The output file is empty.</p>";
            return;
        }
        elements.outputDiv.innerHTML = Object.entries(data).map(([algoName, tasks]) => {
            const hasPriority = tasks.length > 0 && tasks[0].priority !== undefined;
            return `
                <h3 class="algorithm-title">${algoName}</h3>
                <table class="output-table">
                    <thead>
                        <tr>
                            <th>Task Name</th>
                            <th>Start Time</th>
                            <th>Finish Time</th>
                            ${hasPriority ? '<th>Priority</th>' : ''}
                        </tr>
                    </thead>
                    <tbody>
                        ${tasks.map(task => `
                            <tr>
                                <td>${task.name}</td>
                                <td>${task.start_time}</td>
                                <td>${task.finish_time}</td>
                                ${hasPriority ? `<td>${task.priority}</td>` : ''}
                            </tr>
                        `).join('')}
                    </tbody>
                </table>`;
        }).join('');
    }

    function toggleUI(enable) {
        [elements.submitBtn, elements.taskCount, elements.minBurst, elements.maxBurst, elements.priorityEnabled]
        .forEach(el => el.disabled = !enable);
    }
});