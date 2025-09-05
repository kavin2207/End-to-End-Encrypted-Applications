import asyncio
import redis.asyncio as redis


async def listen_messages(receiver_id):
    r = redis.Redis()
    pubsub = r.pubsub()
    await pubsub.subscribe(f"user:{receiver_id}")
    async for message in pubsub.listen():
        if message["type"] == "message":
            print("Received:", message["data"].decode())


asyncio.run(listen_messages("user2"))
