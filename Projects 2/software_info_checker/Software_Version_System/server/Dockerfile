FROM node:18-alpine

WORKDIR /app

# Copy package files
COPY package*.json ./

# Install dependencies
RUN npm install --production

# Copy source code
COPY . .
COPY config.ini ./config.ini

# Create directories for persistence
RUN mkdir -p logs data

# Create volume for data persistence
VOLUME ["/app/data", "/app/logs"]

# Expose port 3333
EXPOSE 3333

# Start server
CMD ["npm", "start"]