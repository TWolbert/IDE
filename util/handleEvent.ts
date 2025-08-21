import { events } from "./defineEventHandler";

export async function handleEvent(widgetName: string, event: string, data: any): Promise<string> {
    console.log(`Handling event for widget: ${widgetName}, event: ${event}, data:`, data);
    console.log("looking for " + `${widgetName}:${event}`)
    console.log(events)
    // Return result of handler
    const handlers = events[`${widgetName}:${event}`] || [];
    for (const handler of handlers) {
        const result = handler(widgetName, event, data);
        if (result) {
            return await result;
        }
    }
    return "No handler found";
}
