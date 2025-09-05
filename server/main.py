from fastapi import FastAPI, Depends
from sqlalchemy.orm import Session
from pydantic import BaseModel
from datetime import datetime
from .redis_client import publish_message
import json
import uuid

from .db import SessionLocal, init_db, Message

app = FastAPI(title="End-to-End Encrypted Messenger Relay")

# Initialize DB
init_db()


# Dependency for DB session
def get_db():
    db = SessionLocal()
    try:
        yield db
    finally:
        db.close()


# In-memory store (replace with Postgres/Redis later)
MESSAGES = []


class MessageIn(BaseModel):
    sender_id: str
    receiver_id: str
    ciphertext: str  # keep old name if desired; expecting BASE64 string
    nonce: str  # base64 nonce (optional if you include nonce in ciphertext)
    timestamp: datetime = datetime.utcnow()


@app.post("/send")
async def send_message(msg: MessageIn, db: Session = Depends(get_db)):
    # store the base64 ciphertext (no decoding server-side needed)
    db_msg = Message(
        sender_id=msg.sender_id,
        receiver_id=msg.receiver_id,
        ciphertext=msg.ciphertext,  # store base64 string
    )
    db.add(db_msg)
    db.commit()
    db.refresh(db_msg)

    # Publish to Redis (send base64 as-is)
    await publish_message(
        f"user:{msg.receiver_id}",
        json.dumps(
            {
                "id": db_msg.id,
                "sender_id": db_msg.sender_id,
                "ciphertext": db_msg.ciphertext,
                "nonce": msg.nonce,  # include nonce in pubsub payload
                "timestamp": str(db_msg.timestamp),
            }
        ),
    )

    return {"status": "queued", "msg_id": db_msg.id}


@app.get("/receive/{receiver_id}")
def receive_messages(receiver_id: str, db: Session = Depends(get_db)):
    inbox = db.query(Message).filter_by(receiver_id=receiver_id, delivered=False).all()
    for m in inbox:
        m.delivered = True
    db.commit()
    return {
        "messages": [
            {
                "id": m.id,
                "ciphertext": m.ciphertext,
                "sender_id": m.sender_id,
                "timestamp": m.timestamp,
            }
            for m in inbox
        ]
    }
