// InfantCare - IoT Monitoring Dashboard
// Educational simulation using synthetic sensor data

// Dashboard elements

const motionStatus = document.getElementById("motion-status");
const gestureCount = document.getElementById("gesture-count");
const fallCount = document.getElementById("fall-count");

const xValue = document.getElementById("x-value");
const yValue = document.getElementById("y-value");
const zValue = document.getElementById("z-value");

const alertBox = document.getElementById("alert-box");
const fallCard = document.getElementById("fall-card");
const activityLog = document.getElementById("activity-log");

const canvas = document.getElementById("sensor-chart");
const ctx = canvas.getContext("2d");


// Simulation variables

let currentMode = "idle";

let gestures = 0;
let falls = 0;

let x = 0;
let y = 0;
let z = 1;

let simulationStep = 0;
let lowAccelerationTime = null;
let gestureActive = false;

const maxDataPoints = 60;

const xData = [];
const yData = [];
const zData = [];


// Update date and time

function updateClock() {

    const now = new Date();

    document.getElementById("current-date").textContent =
        now.toLocaleDateString("en-US", {
            weekday: "long",
            month: "long",
            day: "numeric",
            year: "numeric"
        });

    document.getElementById("current-time").textContent =
        now.toLocaleTimeString("en-US");

}

updateClock();

setInterval(updateClock, 1000);


// Generate random values within a range

function randomValue(min, max) {

    return Math.random() * (max - min) + min;

}


// Calculate total acceleration magnitude

function calculateAcceleration(x, y, z) {

    return Math.sqrt(
        x * x + y * y + z * z
    );

}


// Update sensor values on dashboard

function updateSensorDisplay() {

    xValue.textContent = x.toFixed(2) + " g";

    yValue.textContent = y.toFixed(2) + " g";

    zValue.textContent = z.toFixed(2) + " g";

}


// Update motion status

function updateMotionStatus(status, color) {

    motionStatus.textContent = status;

    motionStatus.style.color = color;

}


// Generate synthetic accelerometer readings

function generateSensorData() {

    simulationStep++;

    switch (currentMode) {

        case "idle":

            x = randomValue(-0.03, 0.03);

            y = randomValue(-0.03, 0.03);

            z = randomValue(0.97, 1.03);

            updateMotionStatus("Idle", "#059669");

            break;


        case "movement":

            x = randomValue(-0.65, 0.65);

            y = randomValue(-0.65, 0.65);

            z = randomValue(0.65, 1.40);

            updateMotionStatus("Moving", "#2563eb");

            break;


        case "gesture":

            // Simulate a tilt toward the X-axis

            x = randomValue(0.90, 0.98);

            y = randomValue(-0.08, 0.08);

            z = randomValue(0.25, 0.35);

            updateMotionStatus("Gesture", "#7c3aed");

            if (simulationStep >= 12) {

                currentMode = "idle";

                simulationStep = 0;

            }

            break;


        case "fall":

            // Synthetic low-acceleration phase

            if (simulationStep <= 2) {

                x = randomValue(-0.05, 0.05);

                y = randomValue(-0.05, 0.05);

                z = randomValue(0.05, 0.15);

                updateMotionStatus(
                    "Low Acceleration",
                    "#d97706"
                );

            }

            // Synthetic impact phase

            else if (simulationStep === 3) {

                x = randomValue(0.40, 0.80);

                y = randomValue(0.20, 0.60);

                z = randomValue(2.80, 3.50);

            }

            // Return to resting readings

            else {

                x = randomValue(-0.03, 0.03);

                y = randomValue(-0.03, 0.03);

                z = randomValue(0.97, 1.03);

                if (simulationStep >= 15) {

                    currentMode = "idle";

                    simulationStep = 0;

                }

            }

            break;

    }

    const acceleration = calculateAcceleration(x, y, z);

    detectMotionPatterns(acceleration);

    updateSensorDisplay();

    updateChartData();

    drawChart();

}


// Detect gesture and fall patterns
// Illustrative thresholds for synthetic data only

function detectMotionPatterns(acceleration) {

    const now = performance.now();

    // Low acceleration detection

    if (acceleration < 0.35 &&
        lowAccelerationTime === null) {

        lowAccelerationTime = now;

    }

    // Expire detection window

    if (lowAccelerationTime !== null &&
        now - lowAccelerationTime > 600) {

        lowAccelerationTime = null;

    }

    // Detect impact following low acceleration

    if (lowAccelerationTime !== null &&
        acceleration > 2.5) {

        falls++;

        fallCount.textContent = falls;

        lowAccelerationTime = null;

        updateMotionStatus(
            "Impact",
            "#dc2626"
        );

        showFallAlert();

        addActivity(
            "Simulated fall pattern",
            acceleration,
            "Alert"
        );

    }

    // Detect tilt gesture

    if (
        Math.abs(x) > 0.8 &&
        acceleration > 0.85 &&
        acceleration < 1.15 &&
        !gestureActive
    ) {

        gestureActive = true;

        gestures++;

        gestureCount.textContent = gestures;

        addActivity(
            "Tilt gesture detected",
            acceleration,
            "Gesture"
        );

    }

    // Prevent repeated gesture counts

    if (Math.abs(x) < 0.4) {

        gestureActive = false;

    }

}


// Store accelerometer graph readings

function updateChartData() {

    xData.push(x);

    yData.push(y);

    zData.push(z);

    if (xData.length > maxDataPoints) {

        xData.shift();

        yData.shift();

        zData.shift();

    }

}


// Draw real-time sensor chart

function drawChart() {

    const width = canvas.width;

    const height = canvas.height;

    const left = 50;

    const right = 15;

    const top = 20;

    const bottom = 35;

    const graphWidth = width - left - right;

    const graphHeight = height - top - bottom;

    const minValue = -2;

    const maxValue = 4;

    ctx.clearRect(0, 0, width, height);


    // Convert sensor values to canvas coordinates

    function getY(value) {

        return top +
            ((maxValue - value) /
            (maxValue - minValue)) *
            graphHeight;

    }


    // Draw horizontal grid lines

    ctx.font = "13px Arial";

    ctx.textAlign = "right";

    for (let i = minValue; i <= maxValue; i++) {

        const positionY = getY(i);

        ctx.beginPath();

        ctx.strokeStyle =
            i === 0 ? "#94a3b8" : "#e2e8f0";

        ctx.lineWidth = i === 0 ? 1.5 : 1;

        ctx.moveTo(left, positionY);

        ctx.lineTo(width - right, positionY);

        ctx.stroke();

        ctx.fillStyle = "#64748b";

        ctx.fillText(
            i + " g",
            left - 8,
            positionY + 4
        );

    }


    // Draw vertical grid lines

    for (let i = 0; i <= 6; i++) {

        const positionX =
            left + (i / 6) * graphWidth;

        ctx.beginPath();

        ctx.strokeStyle = "#e2e8f0";

        ctx.lineWidth = 1;

        ctx.moveTo(positionX, top);

        ctx.lineTo(positionX, height - bottom);

        ctx.stroke();

    }


    // Draw individual sensor lines

    function drawLine(data, color) {

        ctx.beginPath();

        ctx.strokeStyle = color;

        ctx.lineWidth = 2.5;

        ctx.lineJoin = "round";

        ctx.lineCap = "round";

        data.forEach((value, index) => {

            const positionX =
                left +
                ((index + maxDataPoints - data.length) /
                (maxDataPoints - 1)) *
                graphWidth;

            const positionY = getY(value);

            if (index === 0) {

                ctx.moveTo(positionX, positionY);

            } else {

                ctx.lineTo(positionX, positionY);

            }

        });

        ctx.stroke();

    }


    // Draw X, Y and Z sensor readings

    drawLine(xData, "#2563eb");

    drawLine(yData, "#059669");

    drawLine(zData, "#7c3aed");


    // X-axis label

    ctx.fillStyle = "#64748b";

    ctx.font = "13px Arial";

    ctx.textAlign = "center";

    ctx.fillText(
        "Recent simulated readings",
        width / 2,
        height - 8
    );

}


// Display simulated fall alert

function showFallAlert() {

    alertBox.hidden = false;

    fallCard.classList.add("alert-active");

}


// Dismiss alert

document.getElementById("dismiss-btn")
    .addEventListener("click", function() {

        alertBox.hidden = true;

        fallCard.classList.remove("alert-active");

    });


// Add activity to history table

function addActivity(activity, acceleration, eventType) {

    const row = document.createElement("tr");

    const timeCell = document.createElement("td");

    const activityCell = document.createElement("td");

    const accelerationCell = document.createElement("td");

    const eventCell = document.createElement("td");

    const badge = document.createElement("span");

    timeCell.textContent =
        new Date().toLocaleTimeString();

    activityCell.textContent = activity;

    accelerationCell.textContent =
        acceleration.toFixed(2) + " g";

    badge.textContent = eventType;

    switch (eventType) {

        case "Normal":

            badge.className = "event-normal";

            break;

        case "Motion":

            badge.className = "event-motion";

            break;

        case "Gesture":

            badge.className = "event-gesture";

            break;

        case "Alert":

            badge.className = "event-alert";

            break;

    }

    eventCell.appendChild(badge);

    row.appendChild(timeCell);

    row.appendChild(activityCell);

    row.appendChild(accelerationCell);

    row.appendChild(eventCell);

    activityLog.prepend(row);


    // Keep the latest 30 activity records

    while (activityLog.children.length > 30) {

        activityLog.removeChild(
            activityLog.lastElementChild
        );

    }

}


// Change simulation scenario

function changeMode(mode) {

    currentMode = mode;

    simulationStep = 0;

    lowAccelerationTime = null;

    gestureActive = false;

    generateSensorData();

}


// Resting sensor button

document.getElementById("idle-btn")
    .addEventListener("click", function() {

        changeMode("idle");

        addActivity(
            "Resting sensor",
            calculateAcceleration(x, y, z),
            "Normal"
        );

    });


// Movement simulation button

document.getElementById("movement-btn")
    .addEventListener("click", function() {

        changeMode("movement");

        addActivity(
            "Movement simulation started",
            calculateAcceleration(x, y, z),
            "Motion"
        );

    });


// Gesture simulation button

document.getElementById("gesture-btn")
    .addEventListener("click", function() {

        changeMode("gesture");

    });


// Fall pattern simulation button

document.getElementById("fall-btn")
    .addEventListener("click", function() {

        changeMode("fall");

    });


// Clear activity history

document.getElementById("clear-history")
    .addEventListener("click", function() {

        activityLog.replaceChildren();

    });


// Reset simulation

function resetSimulation() {

    currentMode = "idle";

    simulationStep = 0;

    gestures = 0;

    falls = 0;

    gestureActive = false;

    lowAccelerationTime = null;

    gestureCount.textContent = "0";

    fallCount.textContent = "0";

    xData.length = 0;

    yData.length = 0;

    zData.length = 0;

    alertBox.hidden = true;

    fallCard.classList.remove("alert-active");

    activityLog.replaceChildren();

    generateSensorData();

    addActivity(
        "Simulation initialized",
        calculateAcceleration(x, y, z),
        "Normal"
    );

}


// Reset button

document.getElementById("reset-btn")
    .addEventListener("click", resetSimulation);


// Initialize the dashboard

resetSimulation();


// Generate synthetic readings every 200 milliseconds

setInterval(generateSensorData, 200);