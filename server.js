const express = require('express');
const bodyParser = require('body-parser');
const http = require('http');
const socketIo = require('socket.io');

const app = express();
const server = http.createServer(app);
const io = socketIo(server);

app.use(bodyParser.json());
app.use(express.static('public')); // Where your HTML file will live

// This endpoint receives the JSON from your ESP8266
app.post('/api/receive', (req, res) => {
    const receivedData = req.body.number_sent;
    console.log("Data received from ESP8266:", receivedData);

    // Send the data to the frontend in real-time
    io.emit('updateDisplay', receivedData);

    res.status(200).send({ status: "Success" });
});

const PORT = 3000;
server.listen(PORT, () => {
    console.log(`Server running on http://localhost:${PORT}`);
});