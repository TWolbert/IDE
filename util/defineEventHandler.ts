import type { EventHandler } from "..";
import type { QtEvents } from "../types";

export function defineEventHandler(widgetName: string, action: QtEvents, handler: EventHandler) {
    events[`${widgetName}:${action}`] = events[`${widgetName}:${action}`] || [];
    events[`${widgetName}:${action}`]?.push(handler);
}

export const events: Record<string, EventHandler[]> = {};