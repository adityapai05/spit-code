# Practical 8 - MongoDB Database Connectivity Setup

## 1. Start MongoDB (one time, in WSL)

    docker run -d --name mongo-dbms -p 27017:27017 -v mongo-data:/data/db mongo:7

Next time: `docker start mongo-dbms`

## 2. Backend

    cd backend
    npm install
    npm start

Expected output:

    Server running on http://localhost:5000
    MongoDB connected: studentsdb

## 3. Frontend

Open `frontend/index.html` in a browser

## Endpoints

| Method | URL             | Purpose        |
|--------|-----------------|----------------|
| POST   | /students       | Create student |
| GET    | /students       | Read students  |
| PUT    | /students/:id   | Update student |
| DELETE | /students/:id   | Delete student |