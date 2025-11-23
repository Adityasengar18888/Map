let map = L.map('map').setView([20.5937, 78.9629], 5); // India center

L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
    maxZoom: 19,
    attribution: 'JIIT NOIDA'
}).addTo(map);

let startMarker = null;
let endMarker = null;
let routeLine = null;
let setMode = null;
const infoBox = document.getElementById('info');

document.getElementById('setStart').onclick = () => {
    setMode = 'start';
};

document.getElementById('setEnd').onclick = () => {
    setMode = 'end';
};

document.getElementById('clearMap').onclick = () => {
    if (startMarker) map.removeLayer(startMarker);
    if (endMarker) map.removeLayer(endMarker);
    if (routeLine) map.removeLayer(routeLine);
    startMarker = endMarker = routeLine = null;
    infoBox.textContent = '';
};

map.on('click', function (e) {
    if (setMode === 'start') {
        if (startMarker) map.removeLayer(startMarker);
        startMarker = L.marker(e.latlng, { draggable: true }).addTo(map).bindPopup('Start').openPopup();
        setMode = null;
    } else if (setMode === 'end') {
        if (endMarker) map.removeLayer(endMarker);
        endMarker = L.marker(e.latlng, { draggable: true }).addTo(map).bindPopup('End').openPopup();
        setMode = null;
    }
});

document.getElementById('findRoute').onclick = async () => {
    if (!startMarker || !endMarker) {
        alert('Please set both start and end points.');
        return;
    }

    const start = startMarker.getLatLng();
    const end = endMarker.getLatLng();

    const url = `https://router.project-osrm.org/route/v1/driving/${start.lng},${start.lat};${end.lng},${end.lat}?overview=full&geometries=geojson`;

    try {
        const response = await fetch(url);
        const data = await response.json();

        if (data.routes.length > 0) {
            const route = data.routes[0].geometry;
            const distance = data.routes[0].distance / 1000; // km
            const duration = data.routes[0].duration / 60; // minutes

            if (routeLine) map.removeLayer(routeLine);

            routeLine = L.geoJSON(route, {
                style: { color: 'red', weight: 5 }
            }).addTo(map);

            map.fitBounds(routeLine.getBounds());

            infoBox.textContent = `Distance: ${distance.toFixed(2)} km | Duration: ${duration.toFixed(1)} min`;
        } else {
            alert('No route found.');
        }
    } catch (error) {
        console.error('Error fetching route:', error);
        alert('Failed to fetch route.');
    }
};