import asyncio
import redis.asyncio as redis

REDIS_URL = "redis://localhost:6379/0"
redis_client = redis.Redis.from_url(REDIS_URL)


async def publish_message(channel: str, message: str):
    await redis_client.publish(channel, message)


async def subscribe_channel(channel: str):
    pubsub = redis_client.pubsub()
    await pubsub.subscribe(channel)
    return pubsub
